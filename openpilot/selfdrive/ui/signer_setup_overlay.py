from __future__ import annotations

import time
import raylib_nb as rl
from openpilot.cereal import log

from openpilot.selfdrive.ui.signer_setup_launcher import overlay_status
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.system.ui.lib.application import FontWeight, TextAlignment, TextAlignmentVertical
from openpilot.system.ui.widgets import Widget
from openpilot.system.ui.widgets.label import UnifiedLabel

AlertSize = log.SelfdriveState.AlertSize


class SignerSetupOverlay(Widget):
  """Parked-only onroad prompt for the three-state enrollment wizard."""
  def __init__(self):
    super().__init__()
    self._status = None
    self._last_read = 0.0
    self._title = UnifiedLabel("", 42, FontWeight.BOLD, alignment=TextAlignment.LEFT,
                               alignment_vertical=TextAlignmentVertical.TOP)
    self._instruction = UnifiedLabel("", 30, FontWeight.ROMAN, alignment=TextAlignment.LEFT,
                                     alignment_vertical=TextAlignmentVertical.TOP,
                                     text_color=rl.Color(235, 235, 235, 255))

  def _update_state(self):
    now = time.monotonic()
    if now - self._last_read >= 0.5:
      self._status = overlay_status()
      self._last_read = now
      if self._status:
        self._title.set_text(self._status["title"])
        self._instruction.set_text(self._status["instruction"])

  def _render(self, rect: rl.Rectangle):
    if not self._status or not ui_state.started or ui_state.engaged:
      return
    if not ui_state.sm.seen["selfdriveState"] or ui_state.sm["selfdriveState"].alertSize != AlertSize.none:
      return
    car_state = ui_state.sm["carState"]
    if not ui_state.sm.seen["carState"] or not car_state.standstill:
      return
    width = min(rect.width - 80, 1100)
    height = 190
    card = rl.Rectangle(rect.x + (rect.width - width) / 2, rect.y + rect.height - height - 42, width, height)
    rl.draw_rectangle_rounded(card, 0.12, 10, rl.Color(10, 10, 10, 225))
    rl.draw_rectangle_rounded_lines_ex(card, 0.12, 10, 3, rl.Color(89, 164, 255, 255))
    progress = max(0, min(100, int(self._status.get("progress", 0))))
    rl.draw_rectangle_rounded(rl.Rectangle(card.x + 18, card.y + card.height - 16,
                                           (card.width - 36) * progress / 100, 6), 1, 4,
                              rl.Color(89, 164, 255, 255))
    self._title.render(rl.Rectangle(card.x + 24, card.y + 17, card.width - 48, 58))
    self._instruction.render(rl.Rectangle(card.x + 24, card.y + 78, card.width - 48, 86))
