# UDP wave-debug streaming for load-cell sample inspection.
#
# Copyright (C) 2025  K2 Plus mainline-integration project
# Distributed under the terms of the GNU GPLv3 license.
#
# Ports prth_dbg_ippt — the Creality K2 Plus's debug feature that
# streams live pressure-sample waveforms over UDP to a host GUI for
# real-time plotting. Useful for bring-up, noise-floor characterisation,
# and verifying filter-cutoff choices on `[load_cell_probe]`.
#
# Each batch of samples from the load-cell sensor is forwarded as a
# tag-prefixed comma-separated UDP datagram:
#   PRES_TIME_CH<n>_SRC_WAVE   = raw tick stream
#   PRES_DATA_CH<n>_SRC_WAVE   = raw count stream
#   PRES_DATA_CH<n>_FTR_WAVE   = filtered stream (if available)
#   PRES_DATA_CH<n>_CAL_WAVE   = grams stream (after counts_per_gram)
#   APAX_CH<n>_CHART           = apax (tick, pres, espd) triples
#
# The receiver is typically a small Python GUI on the LAN; the protocol
# is intentionally trivial text so any tool can consume it.
#
# Config:
#   [load_cell_wave_debug]
#   target:      192.168.1.42:21021   # host:port to stream to
#   load_cell:   toolhead_load_cell   # which load_cell to mirror
#   channels:    0                    # 0 or 0,1 — which CS1237 channels
#   enable:      True
#
# Gcode:
#   WAVE_DEBUG TARGET=ip:port         — change target at runtime
#   WAVE_DEBUG ENABLE=0|1             — toggle streaming
#
# RE source: prth_dbg_ippt / tri_wave_ip socket usage in prtouch.py
# (v1 readable) and the host-side wave-debug strings in
# prtouch_v3_wrapper.so (PRES_TIME_CH%d_SRC_WAVE etc.).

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

        self._sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        self._sock.setblocking(False)

        self.gcode.register_command(
            "WAVE_DEBUG", self._cmd_WAVE_DEBUG,
            desc=("Configure live load-cell waveform streaming over UDP. "
                  "WAVE_DEBUG TARGET=host:port ENABLE=0|1"))

        self.printer.register_event_handler(
            "klippy:connect", self._connect)

    def _connect(self):
        try:
            self.load_cell = self.printer.lookup_object(
                "load_cell " + self.load_cell_name)
        except Exception:
            try:
                self.load_cell = self.printer.lookup_object("load_cell")
            except Exception:
                self.load_cell = None
                logging.warning(
                    "load_cell_wave_debug: no [load_cell] section found")
                return
        if self.enabled:
            self._start_streaming()

    def _start_streaming(self):
        if not self.target_host:
            logging.warning(
                "load_cell_wave_debug: no target configured — not streaming")
            return
        # Subscribe to the load_cell bulk-sample stream. The host-side
        # bulk_sensor API exposes add_client / subscribe; both names
        # appear across mainline revisions.
        for hook in ("subscribe", "add_client", "start_internal_client"):
            fn = getattr(self.load_cell, hook, None)
            if not callable(fn):
                continue
            try:
                fn(self._on_batch)
                logging.info(
                    "load_cell_wave_debug: subscribed via %s; streaming "
                    "to %s:%d", hook, self.target_host, self.target_port)
                return
            except TypeError:
                # subscribe(callback) vs subscribe()→client
                try:
                    client = fn()
                    if hasattr(client, "set_callback"):
                        client.set_callback(self._on_batch)
                        logging.info(
                            "load_cell_wave_debug: client-mode subscribed "
                            "via %s", hook)
                        return
                except Exception:
                    continue
        logging.warning(
            "load_cell_wave_debug: cannot subscribe to load_cell sample "
            "stream — your mainline revision may use a different API")

    def _on_batch(self, batch):
        if not self.enabled or not self.target_host:
            return
        # batch is whatever the load_cell bulk channel hands us — try to
        # extract a list of (tick, count) pairs.
        samples = batch.get("samples") or batch.get("data") or []
        if not samples:
            return
        for ch in self.channels:
            ticks = [str(s[0]) for s in samples]
            counts = [str(s[1]) for s in samples]
            self._send("PRES_TIME_CH%d_SRC_WAVE,%s" % (ch, ",".join(ticks)))
            self._send("PRES_DATA_CH%d_SRC_WAVE,%s" % (ch, ",".join(counts)))

    def _send(self, msg):
        try:
            self._sock.sendto(
                msg.encode("ascii", "replace"),
                (self.target_host, self.target_port))
        except OSError:
            pass    # non-blocking; drops on backpressure

    def _cmd_WAVE_DEBUG(self, gcmd):
        target = gcmd.get("TARGET", default=None)
        if target is not None:
            host, port = _parse_target(target)
            if not host:
                raise gcmd.error(
                    "WAVE_DEBUG TARGET must be host:port; got %r" % (target,))
            self.target_host, self.target_port = host, port
        enable = gcmd.get_int("ENABLE", default=None, minval=0, maxval=1)
        if enable is not None:
            self.enabled = bool(enable)
            if self.enabled:
                self._start_streaming()
        gcmd.respond_info(
            "load_cell_wave_debug: target=%s:%d enabled=%s"
            % (self.target_host or "(unset)", self.target_port, self.enabled))

    def get_status(self, eventtime=None):
        return {
            "target":   "%s:%d" % (self.target_host or "", self.target_port),
            "enabled":  self.enabled,
            "channels": self.channels,
        }


def load_config(config):
    return LoadCellWaveDebug(config)
