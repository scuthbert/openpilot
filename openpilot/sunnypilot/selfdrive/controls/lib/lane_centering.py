"""
EVPilot: one lane centering method at a time.

Blendful (modeld_v2: a nudge toward lane center added to the model's curvature) and Lane Guard (controlsd: keeps the
body clear of lane lines and road edges) both add steering on top of the model, so running both stacks two corrections.
The LaneCentering setting picks one: Off, Blendful or Lane Guard. It replaces the Blendful and LaneGuardEnabled toggles,
which are only read once, to carry an existing choice over.
"""
from enum import IntEnum

from openpilot.common.params import Params


class LaneCentering(IntEnum):
  off = 0
  blendful = 1
  lane_guard = 2


def migrate_lane_centering(params: Params) -> None:
  """Before defaults are filled in at manager start: carry the old toggles over. Both on -> Lane Guard, which works with
  any model (Blendful needs a non-Default one)."""
  if params.get("LaneCentering") is not None:
    return
  if params.get_bool("LaneGuardEnabled"):
    value = LaneCentering.lane_guard
  elif params.get_bool("Blendful"):
    value = LaneCentering.blendful
  else:
    value = LaneCentering.off
  params.put("LaneCentering", int(value), block=True)  # before the defaults loop reads it back


def get_lane_centering(params: Params) -> LaneCentering:
  try:
    return LaneCentering(int(params.get("LaneCentering", return_default=True)))
  except (TypeError, ValueError):
    return LaneCentering.off
