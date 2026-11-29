import json
import zipfile
from pathlib import Path

from openpilot.selfdrive.car.signer_setup import (
  PROFILE_SCHEMA, _state_differential, _topology_consensus, _write_final_package, begin_setup, build_profile, read_state,
)


def report(chassis: int, camera: int, *, confidence: float = 0.9, mode: str | None = None) -> dict:
  status = mode or ("resolved_standard" if (chassis, camera) == (0, 2) else "resolved_reversed")
  return {
    "topology": {
      "topology_resolved": True,
      "observed_chassis_bus": chassis,
      "observed_camera_bus": camera,
      "confidence": confidence,
      "status": status,
    },
    "vehicle_enrollment": {"enrollment_id": "toyota-test"},
    "vehicle": {"available": True, "brand": "toyota", "car_fingerprint": "TEST", "fuzzy_fingerprint": False},
    "firmware_inventory": [{"ecu": "eps", "address": "0x7A1"}],
  }


def write_capture(directory: Path, frames: list[tuple[int, int, str]]) -> None:
  directory.mkdir(parents=True)
  with (directory / "can_capture.jsonl").open("w", encoding="utf-8") as output:
    for bus, address, data in frames:
      output.write(json.dumps({"bus": bus, "address": address, "data": data}) + "\n")


def test_begin_setup_creates_recoverable_state(tmp_path: Path) -> None:
  state = begin_setup(tmp_path)
  assert state["stage"] == "await_nrtd"
  assert Path(state["session_dir"]).is_dir()
  assert read_state(tmp_path)["session_id"] == state["session_id"]


def test_topology_consensus_accepts_reversed_for_analysis_not_control() -> None:
  reports = {stage: report(2, 0) for stage in ("nrtd", "ready", "return_nrtd")}
  result = _topology_consensus(reports)
  assert result["accepted_for_capture_analysis"]
  assert result["mode"] == "reversed"
  assert result["selected_chassis_bus"] == 2
  assert result["selected_camera_bus"] == 0
  assert not result["automatic_control_routing"]


def test_topology_consensus_blocks_conflicting_states() -> None:
  reports = {"nrtd": report(0, 2), "ready": report(2, 0), "return_nrtd": report(0, 2)}
  result = _topology_consensus(reports)
  assert not result["accepted_for_capture_analysis"]
  assert result["conflicts"]


def test_state_differential_finds_ready_only_and_repeat_stability(tmp_path: Path) -> None:
  dirs = {stage: tmp_path / stage for stage in ("nrtd", "ready", "return_nrtd")}
  common = [(0, 0x100, "00" * 8), (2, 0x08A, "11" * 8)]
  write_capture(dirs["nrtd"], common)
  write_capture(dirs["ready"], common + [(2, 0x00F, "22" * 8), (2, 0x321, "33" * 8)])
  write_capture(dirs["return_nrtd"], common)
  result = _state_differential(dirs)
  assert {item["address"] for item in result["ready_only_messages"]} == {"0x00F", "0x321"}
  assert result["sync_0x00f"] == {"ready": True, "nrtd": False}
  assert result["state_contrast_observed"]
  assert result["nrtd_repeat_id_jaccard"] == {"0": 1.0, "2": 1.0}


def test_profile_is_reusable_evidence_not_functional_signer(tmp_path: Path) -> None:
  dirs = {stage: tmp_path / stage for stage in ("nrtd", "ready", "return_nrtd")}
  common = [(0, 0x100, "00" * 8), (2, 0x08A, "11" * 8)]
  write_capture(dirs["nrtd"], common)
  write_capture(dirs["ready"], common + [(2, 0x00F, "22" * 8)])
  write_capture(dirs["return_nrtd"], common)
  reports = {stage: report(0, 2) for stage in dirs}
  profile = build_profile(reports, dirs, {stage: {"standstill": True} for stage in dirs})
  assert profile["schema"] == PROFILE_SCHEMA
  assert profile["research_dataset_status"] == "COMPLETE"
  assert not profile["functional_signer_ready"]
  assert not profile["control_policy"]["automatic_bus_switching"]


def test_final_package_sets_local_active_profile_without_nested_zip_duplication(tmp_path: Path) -> None:
  session = tmp_path / "sessions" / "run"
  captures = {}
  common = [(0, 0x100, "00" * 8), (2, 0x08A, "11" * 8)]
  for stage in ("nrtd", "ready", "return_nrtd"):
    run_dir = session / "captures" / stage / "run"
    frames = common + ([(2, 0x00F, "22" * 8)] if stage == "ready" else [])
    write_capture(run_dir, frames)
    (run_dir / "report.json").write_text(json.dumps(report(0, 2)), encoding="utf-8")
    (run_dir.parent / "redundant.zip").write_bytes(b"nested archive")
    captures[stage] = {"run_dir": str(run_dir), "snapshot": {"standstill": True}}
  state = {"session_dir": str(session), "captures": captures}
  archive, profile = _write_final_package(tmp_path, state)
  assert archive.is_file()
  assert profile["research_dataset_status"] == "COMPLETE"
  active = json.loads((tmp_path / "active.json").read_text(encoding="utf-8"))
  assert active["profile"]["schema"] == PROFILE_SCHEMA
  with zipfile.ZipFile(archive) as package:
    assert any(name.endswith("/profile.json") for name in package.namelist())
    assert not any(name.endswith("redundant.zip") for name in package.namelist())
