"""Jetlink: the large driving model on a computer plugged into the comma's USB-C port (github.com/zoompilot/jetlink).

manager imports this to build its process list and runs it as the gadget owner, so its top level imports the
standard library only. Every hook answers as the link off when jetlink fails, so it never takes a process down.
"""
import functools
import os

API = 4              # the jetlink.openpilot API this adapter is written to
OWNER = 'jetlinkd'   # manager's name for the gadget owner


def _adapter_class():
  from jetlink.openpilot.stock import Stock

  class Adapter(Stock):
    """Stock openpilot, with MADS: lateral-only driving, armed or paused, counts as in control."""
    IN_CONTROL_SERVICES = Stock.IN_CONTROL_SERVICES + ('selfdriveStateSP',)

    def engaged(self, sm) -> bool:
      return super().engaged(sm) or sm['selfdriveStateSP'].mads.enabled

    def action_function(self):
      """Stock modeld's action function, also taking the blendful callback that modeld_v2 always passes.

      With a sunnypilot model selected, modeld_v2 calls get_action_from_model(..., lat_smooth_seconds, blendful), one
      argument more than stock's, so the first large-model frame raised TypeError and took modeld down for the drive
      (route b764cb4ae1def71c/00000007, dev e32b39a27). Blendful's nudge goes on the raw curvature, before smoothing,
      as in modeld_v2's own get_action_from_model."""
      stock = super().action_function()

      def get_action_from_model(model_output, prev_action, lat_action_t, long_action_t, v_ego,
                                lat_smooth_seconds=None, blendful=None):
        from openpilot.selfdrive.controls.lib.drive_helpers import smooth_value
        from openpilot.selfdrive.modeld import modeld as stock_modeld
        lat_smooth = stock_modeld.LAT_SMOOTH_SECONDS if lat_smooth_seconds is None else lat_smooth_seconds
        if blendful is None:
          return stock(model_output, prev_action, lat_action_t, long_action_t, v_ego, lat_smooth)
        action = stock(model_output, prev_action, lat_action_t, long_action_t, v_ego, 0.)  # unsmoothed curvature
        if v_ego > stock_modeld.MIN_LAT_CONTROL_SPEED:
          raw = action.desiredCurvature
          action.desiredCurvature = float(smooth_value(raw + blendful(raw), prev_action.desiredCurvature, lat_smooth))
        return action

      return get_action_from_model

  return Adapter


def adapter():
  return _adapter_class()()


def owner_config():
  return _adapter_class().owner_config()


def main():
  _adapter_class().main()


def link_on() -> bool:
  """The Jetlink setting, read as a file, so it works with no jetlink at all."""
  prefix = os.environ.get('OPENPILOT_PREFIX', '')
  root = os.environ.get('PARAMS_ROOT') or ('/data/params' if os.path.isfile('/AGNOS') else
                                           os.path.expanduser(f'~/.comma{prefix}/params'))
  try:
    with open(os.path.join(root, os.environ.get('OPENPILOT_PREFIX', 'd'), 'JetlinkLink')) as f:
      return f.read().strip() not in ('', '0')
  except OSError:
    return False


def _cloudlog():
  from openpilot.common.swaglog import cloudlog
  return cloudlog


class _NoJetlink:
  """The hooks with no usable jetlink checkout: the link off on every one."""
  def __init__(self, why): self._why = why
  def should_run(self, started, params, CP): return False
  def status(self): return None
  def reason(self): return self._why if link_on() else None
  def prepare(self, chestnut): return False
  def handed_over(self, model): return False
  def state(self, model): return 'none'
  def shutdown_step(self, should_shutdown, reason=''): return should_shutdown
  def runtime(self): return None
  def swap_events(self, tick_s): return None


@functools.cache
def hooks():
  """What every hook line calls, one per process. Never raises."""
  try:
    from jetlink.openpilot.hooks import Hooks
    return Hooks(API, adapter, link_on=link_on, log=_cloudlog)
  except Exception as e:
    try:
      from jetlink.openpilot.hooks import Off
    except Exception:
      return _NoJetlink(f"jetlink is missing: {e}")
    return Off(str(e), link_on=link_on)


def should_run(started, params, CP) -> bool:
  return hooks().should_run(started, params, CP)
