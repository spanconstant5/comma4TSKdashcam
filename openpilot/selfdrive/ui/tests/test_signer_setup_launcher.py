from datetime import UTC, datetime, timedelta

from openpilot.selfdrive.ui.signer_setup_launcher import _stale_capture


def test_launch_without_pid_becomes_stale() -> None:
  recent = {"stage": "launching_nrtd", "pid": None, "updated_utc": datetime.now(UTC).isoformat()}
  old = {**recent, "updated_utc": (datetime.now(UTC) - timedelta(seconds=30)).isoformat()}
  assert not _stale_capture(recent)
  assert _stale_capture(old)


def test_missing_launch_timestamp_is_recoverable() -> None:
  assert _stale_capture({"stage": "launching_ready", "pid": None})
