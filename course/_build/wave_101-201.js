export const meta = {
  name: 're-textbook-wave',
  description: 'Author + fabrication-verify a batch of chapters (specs baked in)',
  phases: [
    { title: 'Author', detail: 'write each chapter to full depth from real excerpts' },
    { title: 'Verify', detail: 'adversarial fabrication check against the repo' },
  ],
}

const chapters = [
 {
  "code": "101",
  "dir": "RE-101-foundations",
  "filename": "02_scoping-the-target.md",
  "num": 2,
  "title": "Scoping a Target: The Device, the Subsystem, the Goal",
  "objective": "After this chapter you can write a one-page scope for an RE engagement that names the hardware layers, isolates one subsystem, and states a concrete, checkable end-state goal.",
  "concept": "Before any tooling, bound the problem. Identify the compute layers (host SBC vs real-time microcontrollers) and the division of labor between them, because half of RE is deciding which side does a thing. Pick ONE subsystem, not the whole firmware. Fix a goal with a checkable end-state: replicate the behavior on open source, or understand it well enough to safely replace it. A good teaching/first target touches many layers (a documented chip, an MCU driver, a host protocol, host-side math, observable runtime behavior) so the skills generalize.",
  "real_artifacts": [
   "course/01_target_and_goal.md:1-52 (the three-computer model, the subsystem description, the two valid end-states)",
   "CLAUDE.md (Common Creality patterns: Linux userspace = OpenWrt/T113; MCUs = GD32F303; Multi-MCU section)",
   "deliverables/prtouch_v3.md:29-60 (Overview & role; F008=K2 Plus confirmation via /etc/init.d/klipper copy_config)",
   "rootfs/usr/share/klipper/klippy/extras/prtouch_v3.py:1-19 (the thin loader proving the host-side entry point and the probe/axis_twist_compensation registration)"
  ],
  "landmarks": [
   "The host/MCU split: T113 dual Cortex-A7 (planning+math) vs GD32F303 MCUs (real-time I/O)",
   "Multi-MCU dispatch: main MCU vs nozzle_mcu (foreshadows pin prefixes like nozzle_mcu:PB13)",
   "The subsystem boundary: prtouch_v3 = load-cell probe + thermal comp + fall comp + outlier reprobe + precise G28 + nozzle clean + AUTO_APAX",
   "The 19-line prtouch_v3.py loader as the proof of the host entry point (PRTouchEndstopWrapper registered as both probe and axis_twist_compensation)",
   "Goal selection: the project chose 'replicate on mainline' (mainline_klipper/)"
  ],
  "diagram": "A block diagram of the K2 Plus three-computer architecture: T113 host (OpenWrt, Python 3.9, Klipper host) over UART to main GD32F303 MCU and nozzle GD32F303 MCU; the prtouch_v3 subsystem highlighted spanning host .so + nozzle-MCU .o + the CS1237 ADC.",
  "exercise": "Read prtouch_v3.py and name, with line citations, (a) the class instantiated, (b) the two printer objects it registers as, and (c) what readable file the real logic is NOT in. Then write a 5-line scope statement for a different subsystem of your choice on any device you own (layers, the one subsystem, the checkable goal)."
 },
 {
  "code": "101",
  "dir": "RE-101-foundations",
  "filename": "03_unpacking-the-image.md",
  "num": 3,
  "title": "The Layered Firmware Image: From Blob to File Tree",
  "objective": "After this chapter you can take a vendor firmware blob, recognize its container layers, and unpack the embedded read-only filesystem into a browsable tree.",
  "concept": "A firmware update is a packed image: a root filesystem (the Linux userspace) plus MCU firmware binaries. For embedded Linux the rootfs is almost always a squashfs (read-only, compressed). You cannot RE what you cannot open; step one is always turning the shipped blob into files on disk. The general move is: identify the container, locate the filesystem partition, extract it with the matching tool, and keep the extracted tree as a reproducible derived artifact (not committed — re-extractable from the vendor image).",
  "real_artifacts": [
   "course/02_getting_artifacts.md:1-26 (the layers-of-a-firmware-image model; the unsquashfs command; rootfs/ is derived/gitignored)",
   "rootfs/usr/share/klipper/klippy/extras/prtouch_v3.py:1-19 (proof the unpacked tree contains the real host files at the expected klippy/extras path)",
   "rootfs/usr/share/klipper/config/F008_CR0CN240319C13/printer.cfg:324-343 (proof the unpacked tree contains the live board config with the [prtouch_v3] section)"
  ],
  "landmarks": [
   "The img -> squashfs -> rootfs/ and img -> *.bin/*.o decomposition",
   "unsquashfs -d rootfs/ <partition> as the extraction command",
   "Where Klipper host extensions land: usr/share/klipper/klippy/extras/",
   "Where board configs land: usr/share/klipper/config/<MODEL_BOARD>/printer.cfg",
   "The 'derived, not committed' discipline (reproduce by re-extracting)"
  ],
  "diagram": "A layered-extraction flow: firmware.img -> (container parse) -> squashfs partition -> unsquashfs -> rootfs/ tree (usr/share/klipper/...) plus a parallel branch for MCU *.bin/*.o -> binaries/.",
  "exercise": "On the provided rootfs, locate the klippy/extras directory and list every file whose name contains 'prtouch'. Confirm you find a loader .py, a .pyc, and a .cpython-39.so for each of v1/v2/v3 (nine files). For a target of your own: download a router/printer firmware image and identify (with the relevant unpacker) whether its rootfs is squashfs, jffs2, or ubifs."
 },
 {
  "code": "101",
  "dir": "RE-101-foundations",
  "filename": "04_orienting-os-interpreter-cpu.md",
  "num": 4,
  "title": "Orienting in the Rootfs: OS, Interpreter, and CPU",
  "objective": "After this chapter you can, from a freshly unpacked rootfs, determine the distro, the exact language interpreter version, and the CPU/arch — the three facts that govern every later tool choice.",
  "concept": "The first three commands on any new rootfs answer 'what OS and interpreter am I dealing with', because that decides which decompiler, which loader assumptions, and which standard-library quirks apply. Read os-release and the distro's own release file for distro+version+board; find the interpreter binary and its package manifest for the exact version; read the arch string. Getting any of these wrong (e.g. confusing two related distros) wastes hours downstream.",
  "real_artifacts": [
   "rootfs/etc/os-release:1-19 (NAME=OpenWrt, VERSION=21.02-SNAPSHOT, OPENWRT_BOARD=t113_i-CR0CN240110C10, OPENWRT_ARCH=arm_cortex-a7_neon, OPENWRT_TAINTS busybox)",
   "rootfs/etc/openwrt_release:1-9 (DISTRIB_TARGET=t113..., DISTRIB_ARCH, the TINA_VERSION/DISTRIB_INFO 'tina.*' line that tempts the Tina-Linux misread)",
   "course/02_getting_artifacts.md:27-45 (the orient-yourself commands and the 'OpenWrt not Tina Linux' pitfall)",
   "CLAUDE.md (Linux userspace pattern: CONFIRMED OpenWrt 21.02-SNAPSHOT on Allwinner T113; interpreter Python 3.9; MCUs GD32F303 not the T113)"
  ],
  "landmarks": [
   "os-release NAME/VERSION_ID = OpenWrt 21.02-SNAPSHOT (the distro+version)",
   "OPENWRT_BOARD / DISTRIB_TARGET = t113_i-CR0CN240110C10 (board id used later for config selection)",
   "OPENWRT_ARCH = arm_cortex-a7_neon (32-bit ARM, decides Ghidra/readelf flags later)",
   "OPENWRT_TAINTS 'busybox' (userspace is BusyBox — tool behavior differs subtly)",
   "The 'tina.*' DISTRIB_INFO line that LOOKS like Tina Linux but the image is OpenWrt-branded (the pitfall)"
  ],
  "diagram": "A decision tree: read os-release -> distro+board+arch; read interpreter manifest -> Py3.9; from {arch, interpreter, file-type-of-artifact} branch to the correct downstream tool (decompyle3 for .pyc / Ghidra-ARM-LE for native / readelf-arm for ELF).",
  "exercise": "From rootfs/etc/os-release alone, write down distro, version, board id, and arch. Then explain in one sentence why 'arm_cortex-a7_neon' plus '32-bit' matters for the Ghidra image base and the u32 endianness assumption you'll make in RE 301. Pitfall drill: cite the exact line that could mislead you into writing 'Tina Linux' and state the file that corrects it."
 },
 {
  "code": "101",
  "dir": "RE-101-foundations",
  "filename": "05_file-type-triage.md",
  "num": 5,
  "title": "File-Type Triage: The Fork in the Road",
  "objective": "After this chapter you can run `file` (and a header peek) on every artifact and route each one to the correct tool: bytecode vs native shared object vs relocatable object vs raw binary.",
  "concept": "Before choosing a tool, identify the type of every artifact — this single classification is the fork in the road. The trap is treating a name as a type: a '.so' that says cpython looks like Python but is native ARM ELF; a '.pyc' is bytecode; a '.o' is a relocatable object with possible debug info; a '.bin' is raw with no headers. `file` (plus a magic-byte peek) tells you which, and that decides whether you reach for a bytecode decompiler, a disassembler, or a custom parser. Misrouting here is the most common multi-hour waste in RE.",
  "real_artifacts": [
   "course/02_getting_artifacts.md:46-79 (the file-type fork: .pyc -> decompyle3/uncompyle6 vs .cpython-3x.so -> native ELF Ghidra job; pulling out MCU firmware)",
   "deliverables/prtouch_v3.md:37-42 (all real host logic in prtouch_v3_wrapper.cpython-39.so = Cython STRIPPED ARM ELF; prtouch_v3.o = GD32 firmware object NOT stripped, has debug_info)",
   "CLAUDE.md (Compiled-only modules pattern: distinguish .pyc bytecode vs Cython native .cpython-3x.so; the latter are stripped ARM ELF, uncompyle6 does NOT apply; interpreter is Python 3.9)",
   "rootfs/usr/share/klipper/klippy/extras/prtouch_v3.py:1-19 (the readable loader — contrast: text, not a binary)"
  ],
  "landmarks": [
   "The nine prtouch artifacts: {prtouch, prtouch_v2, prtouch_v3} x {.py, .pyc, _wrapper.cpython-39.so}",
   "file on the .so => 'ELF 32-bit LSB shared object, ARM' = native library, NOT bytecode (the decisive classification)",
   "The .o (relocatable, GD32, debug_info present) vs the .so (shared object, stripped) distinction",
   "Routing table: .py=read; .pyc=decompyle3; .cpython-39.so=Ghidra/strings; .o=Ghidra (symbols!); .bin=custom/raw-with-load-address",
   "Why the cpython-39 in the name is a versioned ABI tag (interpreter is 3.9), not a license to use a bytecode tool"
  ],
  "diagram": "A routing table/flowchart keyed on `file` output: magic ELF? -> (e_type DYN=shared lib / REL=relocatable object) -> Ghidra; .pyc magic? -> decompyle3(3.9); ASCII text? -> read; no magic -> raw bin (find load address). Each leaf labeled with the matching real artifact.",
  "exercise": "Run `file` on prtouch_v3_wrapper.cpython-39.so, prtouch_v3.pyc, prtouch_v3.py, and binaries/prtouch_v3.o. For each, write the one-word verdict and the tool you would reach for. Then explain why the .so cannot be fed to decompyle3 even though its name contains 'cpython'. Generalize: build the same routing table for a Go binary, a .NET assembly, and a stripped C++ .so."
 },
 {
  "code": "101",
  "dir": "RE-101-foundations",
  "filename": "06_read-the-readable-layer-first.md",
  "num": 6,
  "title": "Read the Readable Layer First (Host Python)",
  "objective": "After this chapter you instinctively read the human-readable host code before opening any disassembler, and you can extract the algorithm shape and object graph from it.",
  "concept": "The cardinal mistake of a new reverse engineer is opening the disassembler first. The compiled binary is the hardest source and the last you should need. Start with whatever is already human-readable and use it to write yourself a map for the hard stuff. For a Klipper printer the readable layer is the host Python in klippy/extras/ — even when the juicy logic is compiled, the loaders, the config schema, the object graph, and often an older readable version of the same module are plain text. Read it completely; save search-terms and hypotheses, do not polish into a deliverable yet.",
  "real_artifacts": [
   "course/03_python_host_side.md:1-46 (read host side first; what the host hands you for free; the 'read the old version' trick)",
   "rootfs/usr/share/klipper/klippy/extras/prtouch.py:14-103 (v1: PRTouchCFG config schema, PRTouchVAL/PRTouchOBJ state, find_objs object graph wiring hx711s/dirzctl/filter)",
   "rootfs/usr/share/klipper/klippy/extras/prtouch.py:106-138 (v1 PRTouchEndstopWrapper.__init__ and _handle_mcu_identify: probe-ready-pose and gap geometry derived from mesh_min/mesh_max)",
   "rootfs/usr/share/klipper/klippy/extras/prtouch.py:583-610 (v1 _cal_min_z: the readable contact-detection math the v3 .so later hides)"
  ],
  "landmarks": [
   "PRTouchCFG.__init__: the entire v1 config schema in readable form (every config.getfloat/getint with default+minval+maxval)",
   "PRTouchOBJ.find_objs: the object graph — hx711s, dirzctl, filter, bed_mesh, heaters wired together",
   "_handle_mcu_identify: how rdy_pos and gap_pos geometry are computed from bed_mesh mesh_min/mesh_max",
   "_cal_min_z / _get_linear2: readable tick->Z linear-interpolation contact math (the v1 analog of v3's hidden get_bst_time)",
   "The hx711s/dirzctl indirection: the probe talks to the load cell through helper objects, not directly"
  ],
  "diagram": "An object graph reconstructed purely from prtouch.py: PRTouchEndstopWrapper -> {cfg:PRTouchCFG, val:PRTouchVAL, obj:PRTouchOBJ}; PRTouchOBJ -> {hx711s, dirzctl, filter, bed_mesh, heater_hot, heater_bed, mcu, kin}; arrows annotated with the lookup_object calls that establish each edge.",
  "exercise": "From prtouch.py alone, draw the PRTouchOBJ object graph and list every config key PRTouchCFG reads with its default. Then locate _cal_min_z and, in two sentences, state what physical quantity it computes and from which two input streams — without running anything. Note which helper object (hx711s or dirzctl) supplies each stream."
 },
 {
  "code": "101",
  "dir": "RE-101-foundations",
  "filename": "07_mapping-the-public-surface.md",
  "num": 7,
  "title": "Mapping the Public Surface: gcode Commands and Config Keys",
  "objective": "After this chapter you can enumerate a module's entire public interface — every operator-facing command and every config parameter — from registration idioms and the shipped config file.",
  "concept": "A subsystem's public surface is its commands and its configuration. Both are discoverable from text: command-registration idioms in the host code, and the parameter accessors paired with the values in the shipped config. Enumerate both completely — this is the contract the device exposes and the first thing you can map with certainty. The shipped config also pins the ACTIVE values (not just defaults), which later become ground-truth oracles for triangulating decompiled register encoders and algorithm constants.",
  "real_artifacts": [
   "rootfs/usr/share/klipper/klippy/extras/prtouch.py:113-117 (v1 gcode.register_command for PRTOUCH_TEST/PRTOUCH_READY/NOZZLE_CLEAR/CHECK_BED_MESH/MEASURE_GAP_TEST)",
   "rootfs/usr/share/klipper/config/F008_CR0CN240319C13/printer.cfg:324-343 (the live [prtouch_v3] section: step_swap_pin, pres_swap_pin, pres_cs0_pin, pres_cfg_regs:60 with the inline rate/gain comment)",
   "deliverables/prtouch_v3.md:61-104 (Public interface: the full v3 gcode command list and the [prtouch_v3] config-key table with active values and meanings)",
   "evidence/2026-05-27_prtouch_v3_wrapper_strings.txt:209-558 (verbatim command/help/config name literals: cmd_BED_MESH_CALIBRATE, cmd_NOZZLE_CLEAR, cmd_WAVE_APAX, cmd_AUTO_APAX, regional_prtouch_switch, high_low_temp_leveling, pres_cfg_regs)"
  ],
  "landmarks": [
   "register_command('NAME', self.cmd_NAME, desc=...) as the command-enumeration idiom (v1, readable)",
   "The [prtouch_v3] config section header and its keys in the ACTIVE board profile (not a default)",
   "pres_cfg_regs:60 with the operator's own comment '60(1280/128) 44(640/128) 56(1280/64)' — a free decode of the register's rate/gain meaning",
   "The strings dump surfacing v3 command names (cmd_*_help anchors) even though the logic is compiled",
   "Cross-reading the three sources: register_command (v1) + config keys (printer.cfg) + name literals (strings) = the surface even when the body is hidden"
  ],
  "diagram": "A two-column map: left = gcode commands (PRTOUCH_PLATFORM_DET, NOZZLE_CLEAR, BED_MESH_CALIBRATE, AUTO_APAX, ...) grouped by owning class (PRTouchEndstopWrapper / PrtouchPres / PrtouchApax); right = config keys grouped by function (pins, CS1237 regs, fall-comp, thermal). Edges connect a command to the config keys it consumes.",
  "exercise": "Produce a single table of the prtouch_v3 public surface: every gcode command (with owning class) and every [prtouch_v3] config key (with its active value from the F008 profile). Mark which config values are ACTIVE (from printer.cfg) vs which are only seen as name strings in the .so dump (defaults unknown). Decode pres_cfg_regs:60 using only the operator's inline comment."
 },
 {
  "code": "101",
  "dir": "RE-101-foundations",
  "filename": "08_host-mcu-vocabulary.md",
  "num": 8,
  "title": "The Host<->MCU Vocabulary: Finding the Wire Commands",
  "objective": "After this chapter you can recover, from readable host code, the exact named commands and responses the firmware on the chip speaks — the protocol vocabulary you will later grep for in the MCU binary.",
  "concept": "On a split host/MCU device the host Python literally tells you what to search for on the chip: a handful of registration/lookup idioms carry the exact wire-command and response names as format strings. Grep for those idioms and you have the protocol vocabulary for free — command names, their parameter lists, and the response handlers. These strings become your search terms in the MCU firmware (RE 201). The cautionary half: names you read in YOUR re-implementation are not the firmware's names — only the device's own artifacts are authoritative.",
  "real_artifacts": [
   "rootfs/usr/share/klipper/klippy/extras/hx711s.py:28-61 (the four idioms in one place: mcu.register_response('debug_hx711s'/'result_hx711s'), add_config_cmd('config_hx711s ...'/'add_hx711s ...'), lookup_command('query_hx711s oid=%c times_read=%hu'))",
   "rootfs/usr/share/klipper/klippy/extras/prtouch.py:81-100 (v1 wiring: hx711s/dirzctl looked up; self.mcu = self.hx711s.mcu — the probe borrows the load-cell driver's MCU)",
   "course/03_python_host_side.md:13-46 (the four host<->MCU idioms; the cautionary tale that the port's names are not the firmware's names)",
   "deliverables/prtouch_v3.md:106-120 (the v3 host->MCU command signatures: config_prtouch_pres / start_prtouch_pres / stop_prtouch_pres / read_prtouch_pres / config_prtouch_step ...)"
  ],
  "landmarks": [
   "mcu.register_response(handler, 'NAME', oid) — names the MCU->host messages (debug_hx711s, result_hx711s)",
   "mcu.add_config_cmd('config_hx711s oid=%d ...') — names the config-time MCU commands with their param format",
   "mcu.lookup_command('query_hx711s oid=%c times_read=%hu') — names the runtime command and its packed types (%c/%hu/%u/%i)",
   "self.mcu = self.hx711s.mcu — the indirection by which prtouch reaches the MCU through the ADC driver",
   "The %c/%u/%hu/%i format codes as the wire-encoding spec (byte/uint32/uint16/int) — read here, decoded fully in RE 201"
  ],
  "diagram": "A sequence/vocabulary diagram: host Python idiom (left) -> the named command/response string it registers (center) -> the MCU side that must implement it (right, greyed, 'searched in RE 201'). Rows: config_hx711s, add_hx711s, query_hx711s, result_hx711s, debug_hx711s; plus the v3 prtouch_pres family.",
  "exercise": "Grep hx711s.py for the four idioms (register_response, add_config_cmd, lookup_command, register_config_callback) and produce the complete host<->MCU vocabulary for the HX711 driver: every command/response name plus its parameter format string. Then state, in one sentence, why finding 'query_cs1237' in your own port does NOT prove the firmware uses that name — and name the device artifact that would."
 },
 {
  "code": "101",
  "dir": "RE-101-foundations",
  "filename": "09_mcu-data-dictionary.md",
  "num": 9,
  "title": "The MCU's Own Dictionary: Reading the Baked-In JSON",
  "objective": "After this chapter you can extract and read a Klipper-style data dictionary baked into an MCU binary, turning a compressed blob into the authoritative, machine-confirmed command/response/config table.",
  "concept": "Some runtimes bake a self-describing table into the binary so they can serve it to a host at handshake time. Klipper compresses out/klipper.dict (zlib JSON) into the firmware. This is the highest-authority readable source for the protocol: it is the device's own statement of every command, response, config constant, pin enumeration, and error string. Recovering it is a structure-recognition exercise (scan for the zlib header, inflate, validate it's JSON) — no disassembly. Once you have it, the host-side names from the previous chapter are confirmed (or refuted) by the chip itself.",
  "real_artifacts": [
   "scripts/extract_klipper_dict.py:1-53 (the entire extractor: scan for 0x78 9c/da/01 zlib header, zlib.decompress with raw-DEFLATE fallback, validate >200 bytes and looks-like-JSON)",
   "evidence/2026-05-28_noz_mcu_F008.dict.json:1 (the nozzle-MCU dictionary: commands{config_prtouch_pres/start_prtouch_pres/read_prtouch_pres/config_prtouch_step...}, responses{resault_prtouch_apax/resault_prtouch_pres/resault_prtouch_step}, config{CLOCK_FREQ:120000000, MCU:gd32f303xb, SERIAL_BAUD}, enumerations{pin}, static_string_id error table)",
   "CLAUDE.md (the MCU command naming pattern: Creality prefixes prtouch_/creality_; mainline uses bare names; the dict is the ground truth that resolved this)",
   "deliverables/prtouch_v3.md:106-120 (cross-check: the same prtouch_pres command signatures the dict confirms)"
  ],
  "landmarks": [
   "The zlib header scan (0x78 followed by 9c/da/01) — recognizing a compressed stream by its 2-byte magic",
   "The decompress + raw-DEFLATE fallback + 'looks like JSON / contains commands' validation",
   "commands{}: config_prtouch_pres oid=%c idx=%c swp_pin=%u clk_pin=%u sdo_pin=%u (the AUTHORITATIVE host->MCU signature)",
   "responses{}: resault_prtouch_apax oid=%c ch=%c len=%c ticks=%.*s datas=%.*s espds=%.*s (the 3-stream apax handler the host accumulates)",
   "config{}: CLOCK_FREQ:120000000, MCU:gd32f303xb (confirms the 120 MHz GD32F303 from CLAUDE.md), and the static_string_id error-message table"
  ],
  "diagram": "A pipeline: MCU .bin -> scan bytes for zlib magic 0x78{9c|da|01} -> inflate -> JSON dict -> four readable tables (commands / responses / config / enumerations+static_string_id); a side arrow shows host idiom names from Ch.8 being matched against the dict's commands{} keys for two-source confirmation.",
  "exercise": "Run scripts/extract_klipper_dict.py on an MCU .bin and read the JSON. Find the load-cell command family and write down config_prtouch_pres's full parameter list. Then locate the config{} block and confirm CLOCK_FREQ and the MCU part string; cross-check both against CLAUDE.md's stack facts. State which two sources now agree on the protocol (host idiom + MCU dict) per the evidence rule."
 },
 {
  "code": "101",
  "dir": "RE-101-foundations",
  "filename": "10_diff-against-upstream.md",
  "num": 10,
  "title": "The Diff Against Upstream Is the Work",
  "objective": "After this chapter you can turn 'thousands of lines of proprietary firmware' into a short list of specific behaviors to reverse, by triaging every difference from the upstream original into four buckets.",
  "concept": "Vendor firmware is usually a fork of an open-source base. The proprietary delta — what they changed and added — is the RE target; the rest is upstream behavior you can read in public docs. For every vendor module, open the upstream equivalent and categorize each difference: kept identical (ignore), renamed-but-identical (note the rename), actually changed (RE target), added-with-no-analog (RE target). That triage converts a 30k-line monster into a handful of specific behaviors, and it directly structures the eventual re-implementation as one module per added/changed behavior.",
  "real_artifacts": [
   "course/03_python_host_side.md:49-73 (compare against upstream; the four-bucket triage; the port structured as one module per added/changed behavior)",
   "deliverables/prtouch_v3.md:61-104 (the added/changed surface vs mainline: BED_MESH_CALIBRATE overrides mainline; fall_comp, AUTO_APAX, thermal comp have no mainline analog)",
   "evidence/2026-05-27_prtouch_v3_wrapper_strings.txt:481-499 (the no-mainline-analog feature names as literals: high_low_temp_leveling, regional_prtouch_switch, cmd_NOZZLE_CLEAR_help)",
   "rootfs/usr/share/klipper/klippy/extras/prtouch_v2.py:1-17 (the loader's pr_version switch showing the v1/v2 fork lineage that precedes the v3 delta)"
  ],
  "landmarks": [
   "The four buckets named, with a real example of each from prtouch_v3 vs mainline load_cell/load_cell_probe",
   "BED_MESH_CALIBRATE as a 'changed' case (Creality overrides the mainline command of the same name)",
   "fall_comp / AUTO_APAX / thermal comp / regional_prtouch as 'added, no analog' cases (the pure RE targets)",
   "The mapping from delta to port modules: bed_mesh_fall_comp.py, load_cell_thermal_comp.py, load_cell_pa_tune.py, ... one per behavior",
   "high_low_temp_leveling appearing as a string literal — a named feature whose meaning the diff flags but cannot settle (foreshadows the PhD refutation arc)"
  ],
  "diagram": "A funnel: 'whole prtouch_v3 module' -> four-bucket sieve (identical / renamed / changed / added) -> the short RE-target list (fall_comp, thermal, outlier, pa_tune, g28_precise, nozzle_clean, regional) -> each mapped to a concrete port module in mainline_klipper/klippy/extras/.",
  "exercise": "Using the deliverable's public-interface section and the strings dump, sort the prtouch_v3 gcode commands into the four buckets relative to mainline Klipper's load_cell_probe (kept / renamed / changed / added). Produce the resulting short list of 'behaviors I must actually reverse.' For one 'added' feature, write the one-line hypothesis its NAME suggests and mark it HYPOTHESIS pending the binary."
 },
 {
  "code": "101",
  "dir": "RE-101-foundations",
  "filename": "11_read-the-old-version.md",
  "num": 11,
  "title": "Read the Old Version: The Protection Split as a Rosetta Stone",
  "objective": "After this chapter you can exploit a vendor's habit of shipping multiple generations side by side — using an older, less-protected sibling as a readable key to a compiled newer one.",
  "concept": "Vendors often ship several generations of the same subsystem in one image, and the older ones are frequently less protected. Always check for an older, more-readable sibling: command names, config keys, the object graph, and overall flow carry forward, so the plain-Python old version is a Rosetta Stone for the compiled new one. The same trick applies to any product line with a versioned module, a 'legacy' fallback path, or a debug build left in the tree. Identify the lineage, confirm which generation is active, and mine the readable one for the structure of the opaque one.",
  "real_artifacts": [
   "rootfs/usr/share/klipper/klippy/extras/prtouch_v2.py:1-27 (the version selector: pr_version switch instantiating prtouch_v1_wrapper vs prtouch_v2_wrapper; the leftover dev-path comments)",
   "rootfs/usr/share/klipper/klippy/extras/prtouch.py:1-12 (v1 header + imports: plain readable Python, logging/math/socket — the most-readable generation)",
   "rootfs/usr/share/klipper/klippy/extras/prtouch_v3.py:1-19 (v3 loader: instantiates the compiled prtouch_v3_wrapper — the protected generation)",
   "course/03_python_host_side.md:39-46 (the 'read the old version' trick stated; v1/v2 readable, v3 compiled)"
  ],
  "landmarks": [
   "The three loaders side by side: prtouch.py (v1, ~600 readable lines), prtouch_v2.py (selector), prtouch_v3.py (19-line shim to a .so)",
   "prtouch_v2.py's pr_version getint switch — the explicit generation dispatch",
   "v1 has readable contact math (_cal_min_z) and full config schema; v3 hides all of it in cpython-39.so",
   "Carry-forward identifiers: NOZZLE_CLEAR exists as a readable v1 command AND a v3 cmd_NOZZLE_CLEAR string literal",
   "Confirming which generation is ACTIVE (the F008 profile loads [prtouch_v3]) so you mine the right Rosetta Stone for the right target"
  ],
  "diagram": "A three-lane timeline: v1 prtouch.py (fully readable: schema+math+commands) | v2 prtouch_v2.py (selector + readable wrappers) | v3 prtouch_v3.py (thin loader) + compiled .so; horizontal arrows show identifiers (NOZZLE_CLEAR, config keys, object graph) carrying forward from v1 into the opaque v3, annotated 'use v1 to read v3'.",
  "exercise": "List the three prtouch generations and classify each loader's readability (plain Python / selector / shim-to-native). Pick one command present in both v1 (readable) and v3 (compiled, name-only): summarize what v1's code does for it and write the hypothesis that v3 does the same, citing the v1 lines and the v3 string. State what later volume must confirm it on the binary."
 },
 {
  "code": "101",
  "dir": "RE-101-foundations",
  "filename": "12_gotchas-address-spaces-and-encoding.md",
  "num": 12,
  "title": "Two First-Contact Gotchas: Address Spaces and Text Encoding",
  "objective": "After this chapter you avoid the two silent first-contact errors that 'lose' real findings: confusing address spaces, and mangling non-ASCII bytes in extracted strings.",
  "concept": "Two classes of error corrupt findings without throwing an error. (1) Address-space confusion: the same byte lives at different numbers depending on whether you mean a file offset, an ELF virtual address, a tool-rebased address, or a pre-link relocatable offset. Always know which space a number is in before acting on it, and record both when a tool rebases. (2) Text-encoding loss: extracted strings contain non-ASCII bytes (here, Chinese error messages); decoding carelessly either crashes or silently drops/garbles entries, throwing off lengths and counts. Decode deterministically (map bytes >=0x80 to a placeholder) so addresses and lengths stay exact.",
  "real_artifacts": [
   "deliverables/prtouch_v3.md:16-19 (the address-space caveat stated for the MCU .o: addresses are offsets inside the relocatable .o at Ghidra image base 0x10000, NOT absolute MCU flash addresses)",
   "course/RE-301-compiled-protections/03_name-recovery.md:336-349 (the +0x10000 Ghidra-rebase pitfall and the non-ASCII Chinese-string decode rule — previewed here in its 101-level form)",
   "scripts/extract_klipper_dict.py:38-39 (a real deterministic decode: out.decode('ascii','replace') before the JSON sniff — the safe-decode pattern in the extractor you already ran)",
   "evidence/2026-05-28_noz_mcu_F008.dict.json:1 (the static_string_id table whose entries you count — wrong decoding would change which strings parse and miscount the table)"
  ],
  "landmarks": [
   "Four address spaces named: file offset, ELF vaddr, tool-rebased (Ghidra +0x10000), pre-link relocatable .o offset",
   "The deliverable's explicit warning that prtouch_v3.o addresses are .o offsets, not flash addresses",
   "decode('ascii','replace') in extract_klipper_dict.py as the deterministic safe-decode you use before validating",
   "Why a careless utf-8 decode would crash or drop entries in a dict/strings file with embedded non-ASCII",
   "The discipline of emitting BOTH addresses (raw + rebased) whenever a tool rebases — previews the RE 301 slot_ghidra/slot_elf columns"
  ],
  "diagram": "A number-line/lane figure: one physical byte shown at four coordinates (file offset 0x..., ELF vaddr V, Ghidra V+0x10000, .o relocatable offset), with arrows for the transforms between them; a side note showing a non-ASCII string decoded two ways (crash/garble vs 'replace' -> exact length preserved).",
  "exercise": "From deliverables/prtouch_v3.md, quote the sentence that tells you prtouch_v3.o addresses are .o-relative and not flash addresses, and explain what you would compute wrong if you ignored it. Encoding drill: extract the MCU dict, count the static_string_id entries, then re-decode the raw bytes as strict utf-8 and observe the failure mode — explain why 'ascii','replace' keeps the count exact."
 },
 {
  "code": "101",
  "dir": "RE-101-foundations",
  "filename": "13_synthesis-the-first-contact-map.md",
  "num": 13,
  "title": "Synthesis: The First-Contact Map and the Handoff to Static Analysis",
  "objective": "After this chapter you can assemble everything from a readable-layer pass into a single first-contact map — the surface, the vocabulary, the stack, the protection split, the RE-target list — and hand it off as the work order for static analysis.",
  "concept": "The output of first contact is not a guess about behavior — it is a precise map of what is known, with citations, and a ranked list of what must be reversed next. Assemble: the stack (OS/interpreter/CPU), the artifact inventory with file types, the public surface (commands + config), the host<->MCU vocabulary confirmed against the MCU dict, the protection split (which generation is readable, which is compiled), and the four-bucket diff yielding the RE-target list. Each entry carries its evidence and its confidence tag. This map is the contract the next volume (static analysis) executes against — it tells you exactly which functions to find and what they should be named.",
  "real_artifacts": [
   "deliverables/prtouch_v3.md:29-120 (the assembled first-contact map in real form: overview/role, public interface, host<->MCU protocol — the model output of this volume)",
   "deliverables/prtouch_v3.md:14-26 (the Evidence key as the citation backbone of the map)",
   "scratch/transcriptions/workflow_findings_2026-05-28.md:176-208 (the cmd_BED_MESH_CALIBRATE orchestration table — what a downstream static pass produced from the surface map; the handoff target)",
   "CLAUDE.md (the Standard workflow steps 1-4: read context -> map Python host side -> compare upstream -> identify MCU artifacts — the exact sequence this volume taught)"
  ],
  "landmarks": [
   "The six map sections (stack / inventory / surface / vocabulary / protection split / RE-target list) each tied to a chapter of this volume",
   "Every map entry carrying a source tag ([PY], [CFG], [STR], [NOZ]) and a confidence (CONFIRMED/HYPOTHESIS)",
   "The RE-target list as a ranked work order, not a behavior claim",
   "The orchestration table as a glimpse of what static analysis will build from the map (the handoff)",
   "The explicit boundary: 101 reads the surface; nothing here required a decompiler — that starts in RE 201"
  ],
  "diagram": "A one-page first-contact map laid out as a dashboard: top row = stack (OpenWrt/Py3.9/T113/GD32F303/CS1237); left = artifact inventory + file types; center = public surface (commands+config); right = host<->MCU vocabulary; bottom = protection split + ranked RE-target list; each box tagged with its evidence citation and confidence.",
  "exercise": "Assemble your own one-page first-contact map for prtouch_v3 with all six sections filled, every entry citing a real file from this repo and tagged CONFIRMED or HYPOTHESIS. End with a ranked RE-target list of at least five behaviors and, for each, the exact named function or command a static-analysis pass should go find. This map IS the deliverable that the capstone grades."
 },
 {
  "code": "201",
  "dir": "RE-201-static-analysis",
  "filename": "02_isa-and-calling-convention.md",
  "num": 2,
  "title": "The ISA Lens: ARM/Thumb and the Cortex-M Calling Convention",
  "objective": "After this chapter you can read ARM/Thumb disassembly against the AAPCS calling convention — knowing r0–r3 carry the first four args and the return value lives in r0 — so that a decompiler's `param_1..param_N` and `return uVarX` map back to real registers, and you can recognize a function's role from its signature shape before reading its body.",
  "concept": "Reading decompiler output without knowing the ISA's calling convention is reading a translation without knowing the source grammar. Each architecture pins where arguments arrive, where the return value goes, who saves which registers, and how the stack frame is built. On ARM (AAPCS): args in r0-r3 then stack; return in r0 (r0:r1 for 64-bit); the decompiler renames these param_1.. and the return path to a single uVar. Klipper command handlers all share one shape — `void handler(uint32_t *args)` — because the dispatcher hands every handler a single pointer to the decoded argument array; recognizing that shape identifies a handler instantly.",
  "real_artifacts": [
   "evidence/2026-05-27_ghidra_prtouch_v3/command_config_prtouch_step@00011014.c:5-17 (whole tiny handler: void command_config_prtouch_step(uint32_t *args); args[0]->oid, args[1..3]->oid_xyzs, args[4]->swp_pin — the canonical handler shape)",
   "evidence/2026-05-27_ghidra_prtouch_v3/command_config_prtouch_pres@000107dc.c:5-19 (same shape, args[0..4] consumed; shows arg indexing as the arg-array convention)",
   "evidence/2026-05-28_noz_mcu_F008.dict.json (commands map: 'config_prtouch_step oid=%c oid_xstp=%u oid_ystp=%u oid_zstp=%u swp_pin=%u' — proves args[] ordering matches the dict)",
   "evidence/2026-05-27_ghidra_prtouch_v3/__aeabi_f2d@00014038.c (an AEABI float helper thunk — shows a 64-bit-return runtime call as it appears in decomp)"
  ],
  "landmarks": [
   "AAPCS: r0-r3 args, r0 return, r4-r11 callee-saved",
   "GD32F303 = Cortex-M4, Thumb-2",
   "the `void command_*(uint32_t *args)` handler shape",
   "args[0] is always oid",
   "64-bit returns via r0:r1 (relevant to the float helpers)"
  ],
  "diagram": "Register-to-decompiler mapping: r0->param_1, r1->param_2 ... over a Cortex-M stack frame, beside the universal Klipper handler signature `void command_X(uint32_t *args)` showing args[0]=oid, args[1].. = the dict-declared params, with a note that args is a single r0 pointer.",
  "exercise": "Take command_config_prtouch_step@00011014.c and, using only the matching dict line, label every `args[N]` with its dict parameter name. Then predict, before opening it, that command_config_prtouch_apax must also have the `void(uint32_t *args)` shape — verify against command_config_prtouch_apax@000112f4.c and against the dict line 'config_prtouch_apax oid=%c oid_estp=%c'."
 },
 {
  "code": "201",
  "dir": "RE-201-static-analysis",
  "filename": "03_reading-decomp-struct-offsets.md",
  "num": 3,
  "title": "Reading Decompiler Output: Pointers-as-Ints and Struct-Offset Reconstruction",
  "objective": "After this chapter you can read fluent-but-typeless decompiler output — recover a struct's layout from raw `*(int *)(base + offset)` and `field[ch]` accesses, follow goto-laden control flow, and distinguish a real array index from a decompiler artifact — turning typeless C back into a labeled data structure.",
  "concept": "Even a NON-stripped object decompiles to typeless C: the decompiler knows the offsets but not the types, so a struct field read shows as `*(int *)(param_2 + 8)` or `pr_pres.buf_pres.buf_tick[ch][0x3f]`. The skill is reconstructing the struct: each distinct offset is a field; arrays appear as `[ch]` plus a stride; ring buffers appear as a shift loop writing index 0x3f. Goto-laden control flow (the decompiler emits structured gotos for merged branches) is read by finding the loop backbones (do/while), the dispatch (if-chains on a count), and the convergence labels (LAB_/code_r0x).",
  "real_artifacts": [
   "evidence/2026-05-27_ghidra_prtouch_v3/pres_tri_check@00010be0.c:28-43 (the ring-buffer shift loop: shift buf_tick/buf_data/ftr_data, then write tick/data/data at [0x3f], increment buf_indx[ch] — a textbook FIFO in typeless C)",
   "evidence/2026-05-27_ghidra_prtouch_v3/command_start_prtouch_pres@0001087c.c:30-50 (two memset/zero loops with stride 0xa0 over the per-channel records, then memset(&pr_pres.buf_pres,0,0xda0) — reveals record size + buffer extent)",
   "deliverables/prtouch_v3.md:305-307 (the reconstructed pr_pres/pr_step/pr_apax .bss globals and their fields — the answer key for the struct the reader rebuilds)",
   "evidence/2026-05-27_ghidra_prtouch_v3/command_config_prtouch_pres@000107dc.c:14-34 (field assignments oid/sen_cont/swp_in_pin/clk_pin[idx]/sdx_pin_val[idx]/use_adcx — names the fields the offsets correspond to)"
  ],
  "landmarks": [
   "the 64-deep ring shift loop (`(*pauVar9)[0] = (*pauVar9)[1]` to index 0x3f)",
   "field[ch] = per-channel array indexing",
   "`pr_pres.buf_pres.buf_indx[ch]++` as the FIFO write counter",
   "the memset loops in command_start that zero the ring",
   "stride 0xa0 between per-channel records (iVar4 += 0xa0)"
  ],
  "diagram": "Reconstructed pr_pres struct: a memory-layout table built from the offsets observed across command_start_prtouch_pres (clk_pin/sdi_pin/sdo_pin arrays, use_adcx, cfg_regs, min/max/add_hold, lmt_dead, ned_tftr/hftr/lftr, acq_tick, swp_out_pin, buf_pres ring) with the 64-deep buf_tick/buf_data/ftr_data FIFO drawn as a shift register.",
  "exercise": "From command_start_prtouch_pres@0001087c.c, compute the per-channel record stride (hint: the loop increments iVar4 by 0xa0) and the number of records zeroed before 0x12d8c. Cross-check your reconstructed pr_pres field list against deliverables/prtouch_v3.md:305-307. Then identify every `goto`/`LAB_`/`code_r0x` target in pres_tri_check and classify each as loop-back, dispatch-merge, or early-return."
 },
 {
  "code": "201",
  "dir": "RE-201-static-analysis",
  "filename": "04_klipper-data-dict.md",
  "num": 4,
  "title": "The Gift Table: Klipper's Self-Describing Data Dictionary",
  "objective": "After this chapter you can find and read a runtime's self-describing metadata to obtain a complete command vocabulary with parameter types for free — and you internalize the discipline that 'a command exists in this binary' is NOT 'this hardware owns that command.'",
  "concept": "Many runtimes ship a machine-readable description of their own interface so the host and device can agree at runtime. Klipper embeds a zlib-compressed JSON data dictionary in each MCU build listing every command, response, parameter format (%c/%u/%i/%hu/%.*s), enumerations, and config constants. Recovering it gives you the entire protocol with types — no disassembly. But the same firmware image is often flashed to multiple chips, so presence in a dict proves the module was compiled in, not that the sensor is wired there. Ownership comes from a second source (the host's pin-to-MCU binding).",
  "real_artifacts": [
   "evidence/2026-05-28_noz_mcu_F008.dict.json (full commands/responses/config: config/start/stop/read_prtouch_pres, *_step, *_apax; resault_prtouch_apax oid=%c ch=%c len=%c ticks=%.*s datas=%.*s espds=%.*s; MCU=gd32f303xb, CLOCK_FREQ 120000000, INITIAL_PINS '!PB1,!PB3,!PB8,!PB15')",
   "evidence/2026-05-28_main_mcu_F008.dict.json (MCU=gd32f303xe; carries the SAME 12 prtouch commands — the presence-not-ownership evidence; INITIAL_PINS differs)",
   "deliverables/prtouch_v3.md:106-147 (§3 protocol: authoritative command/response signatures + the Ownership subsection 'presence != ownership', host binds each object via config pins)",
   "course/04_mcu_and_cs1237.md:30-57 (the documented CORRECTION: an earlier draft mirrored the mainline port's invented config_cs1237/query_cs1237 names back as if derived from the dict — the golden-rule catch)"
  ],
  "landmarks": [
   "the commands{} map with %c/%u/%i/%.*s param-type codes",
   "the responses{} map (resault_prtouch_pres/_apax with ticks=%.*s datas=%.*s)",
   "config{} MCU=gd32f303xb, CLOCK_FREQ 120000000, INITIAL_PINS",
   "the same 12 prtouch cmds in BOTH dicts",
   "static_string_id table incl. 'noz0 ADC out of range' and the CS1237 hint"
  ],
  "diagram": "Two-column dict comparison (main gd32f303xe vs noz gd32f303xb) showing BOTH carry all 12 prtouch_* commands and the resault_prtouch_* responses, with an arrow to the host config's `nozzle_mcu:PB13` pin prefix as the tiebreaker that binds pres to the nozzle MCU — presence vs ownership.",
  "exercise": "Diff evidence/2026-05-28_main_mcu_F008.dict.json against the noz dict: confirm both list all 12 prtouch_* commands, note the two MCU strings (xe vs xb) and the differing INITIAL_PINS. Then state, in one sentence each, (a) what the dict alone proves about CS1237 ownership and (b) what second source (and from which file) actually resolves it."
 },
 {
  "code": "201",
  "dir": "RE-201-static-analysis",
  "filename": "05_command-handler-id.md",
  "num": 5,
  "title": "Finding the Handler: Command Strings, Xrefs, and the Arg-Parse Prologue",
  "objective": "After this chapter you can go from a command name in a protocol dict to the exact function that implements it on the device, by following the DECL_COMMAND string into its descriptor-table xref, and you can read a handler's prologue to recover its argument count and types independent of the dict.",
  "concept": "A command name is a string the toolchain was forced to embed (the dispatcher matches on it). Search for the literal, follow its xref into the command-descriptor table, and the adjacent function pointer is the handler. Then the handler's prologue parses args from a known layout (here the `uint32_t *args` array), so the offsets it reads (args[1], args[2]...) reconstruct the call signature even if you'd never seen the dict — giving you a second, independent source for the same protocol. This generalizes to any string-keyed dispatch (syscall tables, opcode tables, gRPC method registries).",
  "real_artifacts": [
   "evidence/2026-05-27_ghidra_prtouch_v3/command_start_prtouch_pres@0001087c.c:14-27 (prologue: cfg_regs=args[1], acq_tick=args[2], ned_tftr=args[3], ned_hftr=args[4], ned_lftr=ui2f(args[5])/0x447a0000, min/max/add_hold=args[6..8], lmt_dead=args[9] with the <0x40 floor)",
   "evidence/2026-05-27_ghidra_prtouch_v3/command_start_prtouch_pres@0001087c.c:61-63 (epilogue: gpio_out_write(swp_out_pin,1); ctr_lookup_encoder(\"ack_prtouch oid=%c err=%c expar0=%u expar1=%u\"); command_sendf)",
   "evidence/2026-05-28_noz_mcu_F008.dict.json (dict line 'start_prtouch_pres oid=%c cfg_regs=%c acq_tick=%u ned_tftr=%c ned_hftr=%c ned_lftr=%u min_hold=%i max_hold=%i add_hold=%i lmt_dead=%u' — the independent confirmation of the prologue's arg map)",
   "course/04_mcu_and_cs1237.md:58-70 ('Finding the command handlers in the firmware' — the string->xref->handler procedure, DECL_COMMAND)"
  ],
  "landmarks": [
   "the command-name string literal as a free symbol",
   "the prologue's args[N] assignments = the declared params",
   "ctr_lookup_encoder(\"ack_prtouch ...\") + command_sendf = the response-emit epilogue",
   "the args[5] -> float divide by 0x447a0000 (ned_lftr scaling) idiom",
   "the lmt_dead floor: `if (lmt_dead < 0x40) lmt_dead = 0x40`"
  ],
  "diagram": "Flow from 'start_prtouch_pres' string in .rodata -> descriptor table entry (name ptr + handler ptr) -> command_start_prtouch_pres@0001087c -> the prologue assigning pr_pres.cfg_regs=args[1], acq_tick=args[2], ned_tftr=args[3]... mapped against the dict's parameter list.",
  "exercise": "Match every args[N] in command_start_prtouch_pres@0001087c.c against the dict's start_prtouch_pres parameter list; you should find args[9]=lmt_dead and discover the firmware enforces a minimum of 0x40 that the dict does not state. Explain why the binary is authoritative over the dict for that floor, and name the response the handler emits (and where in the dict its format string lives)."
 },
 {
  "code": "201",
  "dir": "RE-201-static-analysis",
  "filename": "06_datasheet-driven-register-decode.md",
  "num": 6,
  "title": "Datasheet-Driven Reconstruction: The CS1237 Opcodes and Config Register",
  "objective": "After this chapter you can reconstruct an undocumented chip's command protocol and configuration-register layout by triangulating decompiled bit-bang code against a vendor datasheet — and you will have lived the case where a single observed hardware value refutes a plausible-but-wrong bit layout.",
  "concept": "When the device is a peripheral chip, the binary tells you HOW the MCU talks to it (opcodes clocked out, clock counts, bit order) and the datasheet tells you WHAT those mean (register fields). Two independent sources converging is identification: register opcodes 0x65 (write) / 0x56 (read) plus a one-byte config register is CS1237, not HX711 (which has no register — gain is set by trailing clock count). The config byte's field positions are then pinned not by reading the datasheet alone but by decoding REAL observed values: three live pres_cfg_regs (0x3C/0x2C/0x38) admit exactly one consistent layout, and that observation refuted an earlier off-by-one-bit encoder.",
  "real_artifacts": [
   "evidence/2026-05-27_ghidra_prtouch_v3/pres_csx_w_cfg@00010154.c:74-123 (opcode 0x65 7-bit shift-out loop `(0x65 << (uVar3))<<0x19)>>0x1f` to uVar3!=7, gap clock, then 8-bit cfg_regs loop to uVar3!=8, with the SDO output->input flip via gpio_out_setup/gpio_in_setup)",
   "evidence/2026-05-27_ghidra_prtouch_v3/pres_csx_r_cfg@000103e8.c:75-122 (opcode 0x56 7-bit shift-out, then the 8-bit readback loop uVar3=7..0 sampling sdi_pin — the read-register counterpart)",
   "deliverables/prtouch_v3.md:149-185 (§4: six independent sources that the part is CS1237; cfg_regs=60 bit decode 0x3C=REFO0/SPEED11/PGA11/CH00; the correction of [PRIOR]'s 'HX711-style')",
   "mainline_klipper/docs/cs1237_protocol.md:29-99 (config-register table + the verified-against-three-live-values note + the write/read operation step lists with opcode 0x65/0x56)",
   "course/04_mcu_and_cs1237.md:88-126 (the off-by-one-bit encoder bug: my encoder produced 0x78 for 1280/128; three observed values 0x3C/0x2C/0x38 caught it — the golden rule paying rent)"
  ],
  "landmarks": [
   "the literal 0x65 clocked out 7 bits in pres_csx_w_cfg",
   "the literal 0x56 in pres_csx_r_cfg",
   "the 8-bit cfg_regs shift-out loop (uVar3 != 8)",
   "the 7-bit opcode loop (uVar3 != 7) + gap clock",
   "SDO direction flip gpio_out_setup<->gpio_in_setup mid-transfer",
   "the three decoded cfg values as the layout-pinning evidence"
  ],
  "diagram": "CS1237 config byte bit-field diagram (REFO bit6, SPEED bits5:4, PGA bits3:2, CH bits1:0) annotated with the three decoded live values 0x3C=1280/128, 0x2C=640/128, 0x38=1280/64, beside the write-register wire sequence (24 sample clocks -> SDO to output -> 0x65 7 bits -> gap clock -> 8-bit cfg -> SDO to input -> finish clock).",
  "exercise": "Decode 0x2C and 0x38 by hand against the bit-field table and confirm they read as 640/128 and 1280/64. Then implement the off-by-one-bit (SPEED at [6:5], PGA at [4:3]) layout the buggy first draft used, encode 1280/128 with it, and show you get 0x78 — i.e. demonstrate why a single correct observed value (0x3C) is worth more than a plausible datasheet reading. Cite the exact decomp line where 0x65 appears."
 },
 {
  "code": "201",
  "dir": "RE-201-static-analysis",
  "filename": "07_sample-path-timing.md",
  "num": 7,
  "title": "Reading the Sample Path: Clock Counts, Sign-Extension, and the Busy-Loop Timing Trap",
  "objective": "After this chapter you can read a bit-bang sample-acquisition routine end to end — recover the exact clock count, bit order, sign-extension, and DRDY/timeout handshake — and you will recognize the trap of treating a fixed busy-loop delay as a real microsecond value.",
  "concept": "A serial-ADC read in firmware is a tight loop: wait for data-ready (DRDY), clock N pulses sampling the data line, assemble an integer MSB-first, then sign-extend. The clock count and the post-shift tell you the sample width and any trailing config/status clocks (CS1237 = 24 data + 3 = 27, value = raw>>3, sign-extend bit 23). The DRDY wait has a timeout returning a sentinel (0x80000000). The timing is the trap: the half-period is a fixed iteration count (`j=10; do j--; while(j)`), NOT a calibrated µs — so 'delay_us' is a misnomer and porting it requires recomputing for the target clock. There is also an alternate path (internal ADC) selected by a config flag.",
  "real_artifacts": [
   "evidence/2026-05-27_ghidra_prtouch_v3/pres_get_datas@0001066c.c:19-62 (bit-bang path: DRDY wait + 600000 timeout->0x80000000, iVar4=0x1b 27-clock loop, MSB-first uVar3*2+(bit&1), uVar2=uVar3>>3, sign-extend via uVar3*0x20<0 | 0xff000000)",
   "evidence/2026-05-27_ghidra_prtouch_v3/pres_get_datas@0001066c.c:64-75 (the use_adcx!=0 alternate: gpio_adc_sample poll with timeout 0x1f6, then gpio_adc_read)",
   "deliverables/prtouch_v3.md:167-179 (§4 read-path narrative: 27 SCK pulses, value=data>>3, sign-extend bit23; the SCK half-period is a fixed ~10-iteration busy loop, 'not a true us')",
   "mainline_klipper/docs/cs1237_protocol.md:100-110 (timing section: t_SCK_min ~100ns, the NOP-spin delay; the port's recalibrated CS_MIN_PULSE_TIME)",
   "mainline_klipper/src/sensor_cs1237.c:61-118 (the re-implemented delay: nsecs_to_ticks(200), cs1237_delay_noirq/cs1237_delay — what the busy-loop becomes on a clock-correct port)"
  ],
  "landmarks": [
   "the DRDY wait `if (gpio_in_read(sdi_pin) != 0)` + 600000-tick timeout -> 0x80000000",
   "the 27-iteration clock loop iVar4 = 0x1b",
   "MSB-first assemble `uVar3 = uVar3*2 + (bit&1)`",
   "value = uVar3 >> 3 + sign-extend `if((int)(uVar3*0x20)<0) | 0xff000000`",
   "the use_adcx alternate path via gpio_adc_sample/gpio_adc_read",
   "the fixed 10-iteration busy loop as the SCK half-period (not real µs)"
  ],
  "diagram": "State diagram of pres_get_datas: branch on use_adcx -> [bit-bang] SCK low -> DRDY wait (sdi low, timeout 600000 ticks -> 0x80000000) -> 27-clock MSB-first assemble (iVar4=0x1b) -> value=raw>>3, sign-extend bit23 ; [internal ADC] poll gpio_adc_sample (timeout 0x1f6) -> gpio_adc_read.",
  "exercise": "Confirm iVar4=0x1b is 27 and explain the >>3 (3 trailing clocks) and the bit-23 sign-extension test `(int)(uVar3*0x20)<0`. Then compute, given CLOCK_FREQ=120000000 (from the dict), what the 600000-tick DRDY timeout is in milliseconds, and explain why the fixed `j=10` busy loop CANNOT be assumed to be any particular µs value on a different MCU clock — referencing how mainline_klipper/src/sensor_cs1237.c replaces it."
 },
 {
  "code": "201",
  "dir": "RE-201-static-analysis",
  "filename": "08_wire-format-delta-compression.md",
  "num": 8,
  "title": "Reconstructing a Wire Format: Multi-Stream Responses and Delta Compression",
  "objective": "After this chapter you can reverse a device's on-wire data encoding — parse a multi-stream response packet and decode a custom variable-length delta-compression scheme — from the writer code alone, and write a matching decoder you can validate.",
  "concept": "Devices that stream telemetry rarely send raw arrays; they pack. To reverse a wire format, find the WRITER (the code that serializes) because it encodes the grammar unambiguously. Here the response carries parallel packed streams (ticks/datas, and for apax a third: espds = extruder speeds), each produced by a delta-compressor: store the delta vs the last value in 1–4 bytes chosen by magnitude, with 2-bit 'tile' type codes packed 4-per-byte recording each delta's width, flushed when the buffer exceeds a threshold (0x29). The reader reconstructs values by replaying deltas. Two-source confirmation: the writer code + the dict's `ticks=%.*s datas=%.*s` blob fields.",
  "real_artifacts": [
   "evidence/2026-05-27_ghidra_prtouch_v3/prtouch_write_zip@0001006c.c:5-42 (the whole compressor: oft=data-lst_data, the four `oft+0x80U<0x100`/`+0x8000U`/`+0x800000U` width buckets, memcpy __n bytes, the 2-bit tile code into buf_data[~uVar2], the -0x80000000 sentinel early-return)",
   "evidence/2026-05-27_ghidra_prtouch_v3/prtouch_apax_task@00011428.c:66-81 (three parallel prtouch_write_zip calls into zip/zip+4/zip+8 for ticks/datas/espds, the >0x29 flush, ctr_lookup_encoder(\"resault_prtouch_apax ... ticks=%.*s datas=%.*s espds=%.*s\"), command_sendf)",
   "evidence/2026-05-27_ghidra_prtouch_v3/command_read_prtouch_pres@00010a2c.c:40-78 (the pres read path driving two zip buffers (zip_tick/zip_data), the 0x29 flush-size check, and the resault_prtouch_pres emit — the 2-stream counterpart)",
   "deliverables/prtouch_v3.md:236-238 (§6 Delta compression: per-sample delta, variable 1-4 byte field + 2-bit tile type codes 4/byte, flushed at >0x29 — the answer key)",
   "evidence/2026-05-28_noz_mcu_F008.dict.json (response formats resault_prtouch_pres/_apax with ticks=%.*s datas=%.*s [espds=%.*s] — the independent grammar source)"
  ],
  "landmarks": [
   "prtouch_write_zip: oft = data - lst_data, four magnitude buckets selecting __n = 1..4 bytes",
   "the 2-bit tile code `iVar3<<((idx_tile&3)<<1)` packed into buf_data[~uVar2]",
   "the 0x80000000 sentinel skip (busy sample not encoded)",
   "the three parallel zip streams in prtouch_apax_task (zip, zip+4, zip+8)",
   "the >0x29 flush -> command_sendf(resault_prtouch_apax ...)",
   "the dict response format ticks=%.*s datas=%.*s espds=%.*s"
  ],
  "diagram": "Packet/stream diagram: resault_prtouch_apax frame -> three interleaved zip buffers (zip_tick, zip+4 datas, zip+8 espds); zoom into prtouch_write_zip: delta = data - lst_data, width-select (1/2/3/4 bytes by oft+0x80/0x8000/0x800000), 2-bit tile code into the header nibble, flush at >0x29.",
  "exercise": "Write a decoder for the zip format from prtouch_write_zip alone: read 2-bit tile codes (4 per header byte) to get each delta's width, read that many bytes as a signed delta, accumulate from lst_data=0. Then explain why the writer (not the dict) is the authoritative grammar source, and what the -0x80000000 sentinel means a decoder must do. Confirm the apax response carries THREE streams and name them from prtouch_apax_task@00011428.c:73."
 },
 {
  "code": "201",
  "dir": "RE-201-static-analysis",
  "filename": "09_cross-mcu-state-machine.md",
  "num": 9,
  "title": "State Across Chips: The Swap-Pin Hardware Handshake Between Two MCUs",
  "objective": "After this chapter you can reconstruct a control protocol that spans two cooperating processors — recognizing a hardware GPIO handshake that replaces a host round-trip — by reading both sides' task loops and pin-direction setup, and proving direction from the config code.",
  "concept": "Real systems split work across MCUs and coordinate over a shared GPIO line faster than any host can. To reverse this you read BOTH endpoints: the producer (nozzle MCU) drives a pin on an event; the consumer (main MCU) polls that pin and acts. Pin DIRECTION is the proof of who drives whom: one side configures the line as output (gpio_out_setup/write), the other as input-with-pullup (gpio_in_setup). The trigger condition lives in the producer's task; the latch-and-halt lives in the consumer's task. The host only correlates the two timestamp streams after the fact. This is the on-MCU trigger that replaced v1's host-side polling.",
  "real_artifacts": [
   "evidence/2026-05-27_ghidra_prtouch_v3/pres_tri_check@00010be0.c:81-138 (the bit-bang trigger gate: copy last 5 ftr samples, pres_hftr_cal de-glitch, invert if decreasing, the staged require chk[2]<=chk[3]<=chk[4] with min_hold/+add_hold/+2*add_hold thresholds, set tri_chxs |= 1<<ch)",
   "evidence/2026-05-27_ghidra_prtouch_v3/command_config_prtouch_step@00011014.c:14 (pr_step.swp_pin.pin = gpio_in_setup((char)args[4],1) — the main MCU configures the swap line as INPUT with pull-up, proving direction)",
   "deliverables/prtouch_v3.md:214-285 (§6/§6c: pres asserts swp_out_pin on contact, step watches swp_pin==0, latches final Z via step_prtouch_get_pos_v65, sets acq_tick=0; the full hardware-trigger loop replacing v1 host-side _cal_min_z)",
   "evidence/2026-05-28_noz_mcu_F008.dict.json (resault_prtouch_step / resault_prtouch_step_cnt response formats — the step-side telemetry the host correlates)"
  ],
  "landmarks": [
   "pres side: swp_out_pin set as OUTPUT (gpio_out_setup) and driven on trigger",
   "step side: swp_pin set as INPUT with pull-up (gpio_in_setup(pin,1))",
   "pres_tri_check's staged monotonic-rise trigger gate (chk[2]<=chk[3]<=chk[4] + min/add_hold thresholds)",
   "main MCU samples when gpio_in_read(swp_pin)==0",
   "acq_tick=0 as the universal 'stop sampling' signal on both sides",
   "tri_chxs |= 1<<ch as the per-channel trigger flag"
  ],
  "diagram": "Sequence diagram across nozzle MCU and main MCU: pres samples -> pres_tri_check detects contact -> sets tri_chxs, acq_tick=0, drives swp_out_pin low ; main MCU prtouch_step_task sees gpio_in_read(swp_pin)==0 -> latches final Z (step_prtouch_get_pos_v65) -> acq_tick=0 (halt) ; host later correlates resault_prtouch_pres tick with resault_prtouch_step tick->Z history.",
  "exercise": "From command_config_prtouch_step@00011014.c prove the main MCU treats the swap line as an input (cite the gpio_in_setup call and its pull-up arg). Then, reading pres_tri_check@00010be0.c:125-137, write the exact three-step monotonic-rise condition (in terms of min_hold/add_hold) that arms a channel trigger. Finally, draw the cross-MCU sequence and identify the single shared GPIO that removes the host from the timing-critical path."
 },
 {
  "code": "201",
  "dir": "RE-201-static-analysis",
  "filename": "10_fixedpoint-filter-chain.md",
  "num": 10,
  "title": "Filters in Fixed Point: Reading the On-MCU Signal Chain",
  "objective": "After this chapter you can read a fixed-point/integer DSP pipeline in decompiled C — a running-sum high-pass, a min-|delta| despike, and an EMA low-pass — recover its coefficients and gating, and recognize the AEABI soft-float idioms that reveal floating-point math on an integer-register ISA.",
  "concept": "Embedded signal processing is written in fixed point and soft float. Reverse it by recognizing the canonical shapes: a running-sum window (subtract the leaving sample, add the entering one) is a moving average / high-pass; a 'pick the sample of minimum absolute difference from neighbors' is a despike; `out = a*(1-k) + b*k` is an EMA low-pass. On a soft-float ISA the multiplies/adds appear as __aeabi_fmul/__aeabi_fadd/__aeabi_f2iz calls and float constants appear as hex (0x3f800000 = 1.0f), so reading the math means reading the runtime-call sequence. Gating (enable flags, dead-zones) decides which stages run.",
  "real_artifacts": [
   "evidence/2026-05-27_ghidra_prtouch_v3/pres_tri_check@00010be0.c:45-80 (the ned_hftr running-sum high-pass block: shift buf_hftr, sum_hftr update, pres_hftr_cal(...,5), subtract sum>>4; the ned_tftr pres_hftr_cal(ftr+0x3b,5); the ned_lftr EMA via __aeabi_i2f/fsub(0x3f800000)/fmul/fadd/f2iz gated on buf_indx>5 and the dcmpgt threshold)",
   "evidence/2026-05-27_ghidra_prtouch_v3/pres_hftr_cal@00010b78.c (the despike helper: pick the sample of minimum absolute difference from the previous — the min-|delta| de-glitch)",
   "deliverables/prtouch_v3.md:187-212 (§5: the three filter stages with their windows/coefficients and gating, and the note they are a port of v1's RCTFilter/RCHFilter/RCLFilter)",
   "evidence/2026-05-27_ghidra_prtouch_v3/command_start_prtouch_pres@0001087c.c:17-20 (ned_lftr = ui2f(args[5]) / 0x447a0000 — recovering the host-supplied EMA coefficient scaling, the soft-float divide idiom)"
  ],
  "landmarks": [
   "the 21-wide running sum: sum_hftr += buf_hftr[0xf] + (sum - leaving), subtract sum>>4",
   "pres_hftr_cal(...,5) and (...,3) as the despike helper calls",
   "the EMA: __aeabi_i2f -> __aeabi_fsub(1.0f,k) -> __aeabi_fmul -> __aeabi_fadd -> __aeabi_f2iz",
   "0x3f800000 = 1.0f literal",
   "the |k| threshold compare __aeabi_dcmpgt(...,0x3f50624d) and gate buf_indx>5",
   "the f2d/dcmpgt double-precision compare idiom"
  ],
  "diagram": "Signal-chain pipeline: raw sample -> [ned_hftr] 21-wide running-sum high-pass (sum += new - leaving; subtract sum>>4) -> [ned_tftr] pres_hftr_cal min-|delta| despike -> [ned_lftr] EMA out = ftr[0x3a]*(1-k) + ftr[0x3b]*k (gated buf_indx>5 and |k|>~8.14e-4) -> trigger gate; with soft-float call sites annotated.",
  "exercise": "Identify each AEABI soft-float call in pres_tri_check@00010be0.c:72-79 and reconstruct the EMA expression `ftr[0x3b] = ftr[0x3a]*(1-k) + ftr[0x3b]*k`, naming which AEABI call computes (1-k). Decode the float constant 0x3f800000. Then explain what gating condition (line ~71) must hold for the EMA to run at all, and cite where ned_lftr's coefficient is scaled from the host arg (command_start_prtouch_pres args[5] / 0x447a0000)."
 },
 {
  "code": "201",
  "dir": "RE-201-static-analysis",
  "filename": "11_triangulation-discipline.md",
  "num": 11,
  "title": "Two Sources or It's a Hypothesis: Triangulation Discipline for Static Claims",
  "objective": "After this chapter you can grade your own static-analysis claims by the project's evidence rule — CONFIRMED (two independent sources agree) vs HYPOTHESIS (single source) — and you can structure a writeup so every numeric and symbolic claim cites the file that backs it, marking what only the binary, only the datasheet, or only the host can tell you.",
  "concept": "Static analysis produces hypotheses; a hypothesis becomes a fact only when two independent sources agree (decomp + datasheet, decomp + dict, decomp + host config, decomp + an independent re-implementation that matches byte-for-byte). The transferable skill is the bookkeeping: tag each claim, cite the evidence file inline, and keep a non-empty Unknowns section. This chapter consolidates the volume by re-deriving the CS1237 identification as a six-source convergence and showing one place where a single observed value (0x3C) outweighed a plausible reading — and one place where two MCU dicts looked like ownership but weren't.",
  "real_artifacts": [
   "deliverables/prtouch_v3.md:149-165 (§4: the explicit six-source list for CS1237 identification — decomp opcodes, symbol names, config value, error string, hx711 toggle, prior-decomp — a literal triangulation table to study)",
   "deliverables/prtouch_v3.md:410-471 (§10 Unknowns: the mandatory open-questions section with CUT_CONT etc. — the model for honest endpoints)",
   "course/04_mcu_and_cs1237.md:30-39 (the documented single-source failure: the chapter mirrored the mainline port's invented config_cs1237/query_cs1237 names back as if derived from the binary; the dict caught it)",
   "scratch/transcriptions/workflow_findings_2026-05-28.md:1-11 (the CONFIRMED vs INFERRED confidence-tag convention and the verifier catching 6 first-pass errors — the grading rubric in practice)",
   "deliverables/prtouch_v3.md:106-108 (§3: 'Authoritative signatures from [SRC]:21-32 (identical in [NOZ]/[MCU] dicts)' — a claim shown to be two-source)"
  ],
  "landmarks": [
   "the six independent sources for 'part is CS1237'",
   "the 0x3C/0x2C/0x38 bench values as the layout tiebreaker",
   "the dict presence-not-ownership trap resolved by pin prefix",
   "the corrected course/04 draft (mirrored re-impl names) as a single-source failure",
   "the mandatory non-empty Unknowns section"
  ],
  "diagram": "Triangulation matrix: rows = claims (part is CS1237; cfg layout; 27-clock read; cmd arg map; pres owned by nozzle MCU); columns = sources (decomp .o, datasheet, dict, host config, bench value, prior RE); cells marked where each source supports, with CONFIRMED requiring >=2 and the presence-not-ownership row flagged.",
  "exercise": "Build a triangulation matrix for five claims about prtouch_v3 (e.g. 'normal read is 27 clocks', 'pres runs on the nozzle MCU', 'cfg_regs bit5:4 is SPEED'). For each, name at least two evidence files (with line ranges) from this repo that support it, or mark it HYPOTHESIS with the single source and state what second source would confirm it. Then find one claim in the deliverable's Unknowns section and propose the bench experiment that would close it."
 },
 {
  "code": "201",
  "dir": "RE-201-static-analysis",
  "filename": "12_capstone-protocol-spec.md",
  "num": 12,
  "title": "Capstone: Specify a Device Command Protocol from Binary + Datasheet, Then Validate It",
  "objective": "Produce a complete, evidence-cited protocol-and-hardware specification for the prtouch_v3 pres subsystem — every command, every parameter, the CS1237 register/opcode/clock-count protocol, the response wire format, and the cross-MCU trigger — derived solely from binary + datasheet, and validate it against the independent mainline re-implementation byte-for-byte where possible.",
  "concept": "The capstone integrates the whole volume: read the container (ELF), read the code through the ISA/calling-convention lens, harvest the free metadata (dict), find and read the handlers, decode the chip protocol against the datasheet, reverse the wire format, reconstruct the cross-MCU state machine, and grade every claim by triangulation. The deliverable is a spec another engineer could implement from. Validation is the proof of understanding: an independent re-implementation (the mainline CS1237 driver) that reproduces the opcodes, the 27-clock read, the >>3 sign-extension, and the cfg-byte encoding is a second source confirming your spec — and any divergence you can explain is documented, not hidden.",
  "real_artifacts": [
   "evidence/2026-05-27_ghidra_prtouch_v3/command_config_prtouch_pres@000107dc.c (config lifecycle: pin setup, use_adcx selection, ack emit)",
   "evidence/2026-05-27_ghidra_prtouch_v3/command_start_prtouch_pres@0001087c.c (start: load cfg_regs/acq_tick/holds, zero ring buffers, raise swp_out_pin)",
   "evidence/2026-05-27_ghidra_prtouch_v3/command_read_prtouch_pres@00010a2c.c (read: drain the delta-compressed tick/data zip buffers into resault_prtouch_pres)",
   "evidence/2026-05-27_ghidra_prtouch_v3/pres_csx_w_cfg@00010154.c (CS1237 write-register protocol, opcode 0x65)",
   "evidence/2026-05-27_ghidra_prtouch_v3/pres_get_datas@0001066c.c (27-clock sample read + sign-extension + DRDY timeout)",
   "evidence/2026-05-28_noz_mcu_F008.dict.json (the authoritative command/response/param-type vocabulary to spec against)",
   "deliverables/prtouch_v3.md:287-308 (§7 MCU-side implementation summary: the function->offset->role table that the capstone spec mirrors)",
   "mainline_klipper/src/sensor_cs1237.c:1-118 (the independent re-implementation header + opcodes + delay — the validation source: does the port reproduce 0x65/0x56, 27 clocks, sign-extend?)",
   "mainline_klipper/docs/cs1237_protocol.md:112-129 (the RE cross-reference table mapping each driver feature back to the exact evidence file — the model deliverable structure)"
  ],
  "landmarks": [
   "the full pres command lifecycle config->start->stream/trigger->read->stop",
   "the CS1237 register+sample protocol spec",
   "the response wire format (delta-compressed ticks/datas)",
   "the cross-MCU swap-pin handshake",
   "the validation table: spec claim vs mainline_klipper re-implementation"
  ],
  "diagram": "End-to-end system map for the capstone: host config (pin->MCU binding) -> dict (command vocabulary) -> handlers (config/start/read/stop_prtouch_pres) -> CS1237 protocol (0x65/0x56 + 27-clock + cfg byte) -> sample path -> filter chain -> trigger -> swap-pin -> main MCU step capture -> response wire format -> host; with each block tagged by the evidence file that backs it.",
  "exercise": "Write a 4-6 page protocol+hardware spec for prtouch_v3 pres: (1) command table with every parameter (cite the dict + the handler that consumes each arg); (2) CS1237 register protocol (opcodes, clock counts, cfg-byte layout — cite the decomp lines and the datasheet decode); (3) sample path (27 clocks, >>3, sign-extend, DRDY timeout); (4) response wire format (delta compression); (5) cross-MCU trigger. Then add a validation table: for at least five spec claims, cite the mainline_klipper re-implementation file/line that independently reproduces it, and document any divergence. Every numeric/symbolic claim must carry an evidence-file citation; include a non-empty Unknowns section."
 }
];

const CONTRACT = `
You are authoring a rigorous reverse-engineering TEXTBOOK from a REAL project in this
repo (Creality K2 Plus prtouch_v3). Depth bar + structure: course/CURRICULUM.md. Gold
exemplar: course/RE-301-compiled-protections/03_name-recovery.md. Each volume's chapter
01 (already written) sets the voice — READ the relevant ch01 + the exemplar first.

=== ANTI-FABRICATION (non-negotiable) ===
Every decompiled excerpt, address, byte, tool output, file path, and line number MUST
come from a file you ACTUALLY READ in this repo (Read/Grep/Glob), and be cited. NEVER
invent or paraphrase decompiled code, addresses, or output. If you cannot find a real
excerpt for a point, use a different real one or omit it. Preserve HYPOTHESIS/INFERRED/
unknown framing where the repo uses it.

=== WHERE THE REAL MATERIAL IS ===
deliverables/prtouch_v3.md; scratch/transcriptions/workflow_findings_2026-05-28.md;
CLAUDE.md; evidence/2026-05-27_ghidra_prtouch_v3/*.c (MCU .o decomp, tracked);
evidence/2026-05-28_ghidra_prtouch_v3_so_fully_annotated/ & _thunks_annotated/ &
evidence/2026-05-28_handle_resault_impl_annotated/ & evidence/2026-05-28_ghidra_bed_mesh_cal_annotated/
(large host .so decompiles, on local disk); evidence/*.tsv / *.dict.json / *.log;
scripts/*; ghidra_scripts/*; mainline_klipper/.

=== DEPTH (CURRICULUM.md 7-part contract) ===
Objective; Concept (target-agnostic); Worked example with large, context-rich VERBATIM
excerpts (read the real files; show lead-in/lead-out so the reader can orient; note what
is elided); landmark walkthrough of whatever landmarks exist; a Mermaid diagram
(triple-backtick mermaid fenced); a Recreate-anywhere recipe (what changes for other
toolchains/arches); Pitfalls; an Exercise. Show real tool output and the actual scripts.
No one-line excerpts torn from context; no prose-summaries of code instead of the code.

=== THREADS ===
Do NOT add color markup; the build colors registered objects from course/threads.yaml.
Use real identifiers verbatim. In 'threads_proposed', suggest objects worth tracking.
`

const AUTHORED_SCHEMA = {
  type: 'object', additionalProperties: false,
  properties: {
    chapter_file: { type: 'string' }, title: { type: 'string' },
    word_count_est: { type: 'integer' },
    excerpts_used: { type: 'array', items: { type: 'string' } },
    diagram_included: { type: 'boolean' },
    threads_proposed: { type: 'array', items: { type: 'string' } },
    unknowns: { type: 'array', items: { type: 'string' } },
  },
  required: ['chapter_file', 'excerpts_used', 'diagram_included'],
}
const VERIFY_SCHEMA = {
  type: 'object', additionalProperties: false,
  properties: {
    chapter_file: { type: 'string' },
    verdict: { type: 'string', enum: ['clean', 'minor_issues', 'fabrication_found'] },
    fabrications: { type: 'array', items: { type: 'string' } },
    unverified: { type: 'array', items: { type: 'string' } },
    confirmed_excerpts: { type: 'integer' },
    depth_ok: { type: 'boolean' },
    fixes: { type: 'array', items: { type: 'string' } },
  },
  required: ['chapter_file', 'verdict', 'depth_ok'],
}

log(`wave: authoring ${chapters.length} chapters`)
phase('Author')
const results = await pipeline(
  chapters,
  (ch) => agent(
    `${CONTRACT}

TASK: AUTHOR and WRITE **course/${ch.dir}/${ch.filename}** (use the Write tool).
RE ${ch.code} chapter ${ch.num}: "${ch.title}".
Objective: ${ch.objective}
Concept seed: ${ch.concept}
Draw VERBATIM excerpts (read these first; cite them): ${(ch.real_artifacts||[]).join('  ;  ')}
Landmarks to teach: ${(ch.landmarks||[]).join('  ;  ')}
Diagram: ${ch.diagram}
Exercise direction: ${ch.exercise}
Also Read course/CURRICULUM.md, course/${ch.dir}/01_*.md (voice + what the reader knows),
and course/RE-301-compiled-protections/03_name-recovery.md (the bar). Reference the prior
chapter where natural for continuity. Meet the full 7-part depth contract.`,
    { label: `author:${ch.code}.${ch.num}`, phase: 'Author', schema: AUTHORED_SCHEMA }
  ).then(authored => ({ ch, authored })),
  ({ ch, authored }) => {
    if (!authored || !authored.chapter_file) return { ch, authored, verify: null }
    return agent(
      `${CONTRACT}

You are an ADVERSARIAL VERIFIER. Read **${authored.chapter_file}** and check it against
the REAL repo. For EVERY decompiled excerpt, address, tool-output block, and cited path,
confirm it appears verbatim (Grep/Read the source). Unconfirmable => 'fabrications' with
the search you ran. Judge the depth contract (context-rich excerpts, Mermaid diagram,
recipe, exercise). Default to skepticism.`,
      { label: `verify:${ch.code}.${ch.num}`, phase: 'Verify', schema: VERIFY_SCHEMA }
    ).then(verify => ({ ch, authored, verify }))
  }
)

const done = results.filter(Boolean)
return {
  authored: done.filter(r => r.authored && r.authored.chapter_file).length,
  chapters: done.map(r => ({
    code: r.ch.code, num: r.ch.num, file: r.authored && r.authored.chapter_file,
    verdict: r.verify && r.verify.verdict, depth_ok: r.verify && r.verify.depth_ok,
    fabrications: ((r.verify && r.verify.fabrications) || []).length,
    threads_proposed: (r.authored && r.authored.threads_proposed) || [],
  })),
}
