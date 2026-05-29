# UDP wave-debug streaming for load-cell sample inspection.
#
# Copyright (C) 2025  K2 Plus mainline-integration project
# Distributed under the terms of the GNU GPLv3 license.
#
# Streams live load-cell sample batches over UDP to a host GUI for
# real-time plotting. Useful for bring-up, noise-floor characterisation,
# and verifying filter-cutoff choices on `[load_cell_probe]`.
#
# Each batch from `[load_cell]` is forwarded as a tag-prefixed comma-
# separated UDP datagram:
#   PRES_TIME_CH<n>_SRC_WAVE   = sample ticks (host monotonic-time)
#   PRES_DATA_CH<n>_SRC_WAVE   = raw counts
#   PRES_DATA_CH<n>_CAL_WAVE   = calibrated grams
#
# The receiver is typically a small Python GUI on the LAN; the protocol
# is intentionally trivial text so any tool can consume it.
#
# Config:
#   [load_cell_wave_debug]
#   target:      192.168.1.42:21021   # host:port to stream to
#   load_cell:   toolhead_load_cell   # which load_cell to mirror
#   channels:    0                    # 0 or 0,1 — published channel ids
#   enable:      True
#
# Gcode:
#   WAVE_DEBUG TARGET=ip:port         — change target at runtime
#   WAVE_DEBUG ENABLE=0|1             — toggle streaming
#
# Implementation note: subscribes via `load_cell.add_client(cb)`
# (verified at load_cell.py:419-420). The callback returns True to stay
# subscribed; False to detach (we detach when streaming is disabled).

import logging
import socket


def _parse_target(s):
    if not s or ":" not in s:
        return None, 0
    host, _, port = s.rpartition(":")
    try:
        return host.strip(), int(port.strip())
    except ValueError:
        return None, 0


class LoadCellWaveDebug:
    def __init__(self, config):
        self.printer = config.get_printer()
        self.gcode = self.printer.lookup_object("gcode")

        target = config.get("target", default="")
        self.target_host, self.target_port = _parse_target(target)
        self.load_cell_name = config.get(
            "load_cell", default="toolhead_load_cell")
        channels_str = config.get("channels", default="0")
        self.channels = [int(c.strip()) for c in channels_str.split(",")
                         if c.strip()]
        self.enabled = config.getboolean("enable", default=False)
        self._subscribed = False

        self._sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        self._sock.setblocking(False)

        self.gcode.register_command(
            "WAVE_DEBUG", self._cmd_WAVE_DEBUG,
            desc=("Configure live load-cell waveform streaming over UDP. "
                  "WAVE_DEBUG TARGET=host:port ENABLE=0|1"))

        self.printer.register_event_handler(
            "klippy:connect", self._connect)

    # ------------------------------------------------------------------ wiring
    def _connect(self):
        self.load_cell = self.printer.lookup_object(
            "load_cell " + self.load_cell_name, None) \
            or self.printer.lookup_object("load_cell", None)
        if self.load_cell is None:
            logging.warning(
                "load_cell_wave_debug: no [load_cell] section found — "
                "streaming disabled")
            return
        if self.enabled:
            self._subscribe()

    def _subscribe(self):
        if self._subscribed or self.load_cell is None:
            return
        if not self.target_host:
            logging.warning(
                "load_cell_wave_debug: no target configured — not streaming")
            return
        # Verified API: load_cell.add_client(callback) where callback
        # receives `{'data': [[time, grams, counts, tare], ...], ...}`
        # and returns truthy to stay subscribed.
        try:
            self.load_cell.add_client(self._on_batch)
            self._subscribed = True
            logging.info(
                "load_cell_wave_debug: subscribed; streaming to %s:%d",
                self.target_host, self.target_port)
        except Exception:
            logging.exception(
                "load_cell_wave_debug: load_cell.add_client failed")

    def set_enabled(self, value):
        """Public setter so load_cell_pa_tune's WAVE_APAX can toggle us."""
        self.enabled = bool(value)
        if self.enabled:
            self._subscribe()
        # When disabling we don't actively detach; _on_batch returns
        # False on the next dispatch, which ApiClientHelper interprets
        # as "remove me from the client list".

    # ------------------------------------------------------------------ data path
    def _on_batch(self, msg):
        """Subscribed callback. Returns False when we want to detach."""
        if not self.enabled or not self.target_host:
            self._subscribed = False
            return False
        # load_cell.py message shape: {'data': [(time, grams, counts, tare), ...], ...}
        samples = msg.get("data") or []
        if not samples:
            return True
        for ch in self.channels:
            ticks  = [str(round(s[0], 6)) for s in samples]
            grams  = [str(round(s[1], 3)) for s in samples if s[1] is not None]
            counts = [str(s[2]) for s in samples]
            self._send("PRES_TIME_CH%d_SRC_WAVE,%s" % (ch, ",".join(ticks)))
            self._send("PRES_DATA_CH%d_SRC_WAVE,%s" % (ch, ",".join(counts)))
            if grams:
                self._send(
                    "PRES_DATA_CH%d_CAL_WAVE,%s" % (ch, ",".join(grams)))
        return True

    def _send(self, msg):
        try:
            self._sock.sendto(
                msg.encode("ascii", "replace"),
                (self.target_host, self.target_port))
        except OSError:
            pass    # non-blocking; drops on backpressure

    # ------------------------------------------------------------------ gcode
    def _cmd_WAVE_DEBUG(self, gcmd):
        target = gcmd.get("TARGET", default=None)
        if target is not None:
            host, port = _parse_target(target)
            if not host:
                raise gcmd.error(
                    "WAVE_DEBUG TARGET must be host:port; got %r"
                    % (target,))
            self.target_host, self.target_port = host, port
        enable = gcmd.get_int("ENABLE", default=None, minval=0, maxval=1)
        if enable is not None:
            self.set_enabled(bool(enable))
        gcmd.respond_info(
            "load_cell_wave_debug: target=%s:%d enabled=%s subscribed=%s"
            % (self.target_host or "(unset)", self.target_port,
               self.enabled, self._subscribed))

    def get_status(self, eventtime=None):
        return {
            "target":     "%s:%d" % (self.target_host or "", self.target_port),
            "enabled":    self.enabled,
            "subscribed": self._subscribed,
            "channels":   self.channels,
        }


def load_config(config):
    return LoadCellWaveDebug(config)
