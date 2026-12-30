# WSTD FLDR

A WCLAP port of [WSTD FLDR](https://github.com/Wasted-Audio/wstd-fldr) 1.1.1 by Wasted Audio (GPL-3.0-or-later). It is not an official build.

Build: `git submodule update --init dep/dpf dep/dpf-widgets dep/wstd.clrs dep/wstd.cmpnnts`, in `dep/dpf` the same for
`dgl/src/pugl-upstream`, then `scripts/build-port.sh ../wstd-fldr` in `circuit-forge`.

## The generated code

The plugin is a Pure Data patch. [hvcc](https://github.com/Wasted-Audio/hvcc) turns it into the C++ code in `generated/`, which the original
doesn't keep in its repository. It was made once, with the hvcc that the original's workflow pins (e04604782a027980f19b111439f434dc13098438)
and Python 3.12, in the root of this repository with its submodules `heavylib` and `wstd.cmpnnts`:

    hvcc WSTD_FLDR.pd -m WSTD_FLDR.json -n WSTD_FLDR -o out -g dpf -p dep/heavylib/ dep/ --copyright "Copyright (c) Wasted Audio 2023 - GPL-3.0-or-later"

`generated/` is `out/plugin/source` without the Makefile and the generated editor, which the original replaces by the one in `override/`,
too. The first commit has it unchanged, the later ones what is listed below. After a change to the patch, do both again.

## What works

Tried by script in the kit's test page, in Chromium, WebKit and Firefox: Fldr, Lmtr and Mix, with Shift for fine steps, releasing the mouse outside
the editor, the reset by a double click. Loading a state with the editor open, also while a knob is held, and after reopening. Damaged
states. All of that with the audio stopped by the host, too. The mouse wheel does nothing, as in the original.

`module.wasm` gives the same samples as the unchanged generated code built for WebAssembly, in 56 scenes at 44.1 to
192 kHz with parameters changing. Against the same code built for the Mac it is at most -144 dB apart in 15 scenes. The code runs one sample at a
time, as in the original's builds for Windows and Linux on x86.

**The released 1.1.1 for Apple Silicon sounds different.** hvcc's code for ARM had a wrong sign in one operation (`__hv_fms_f`), so the folded
signal is upside down there. At Mix 100 % only the sign differs. Below, it is another mixture with the dry signal: with the defaults (Fldr 1,
Mix 50 %) the release nearly cancels itself out, -60 dB instead of -15 dB. hvcc has fixed it since (e604597), WSTD FLDR has had no release after
it. With that one line fixed, the original built for ARM is
-52 to -60 dB apart from this build. The rest comes from ARM code that works on four samples at a time.

Not tested: the page in a native host, touch.

## What was changed

- `HeavyDPF_WSTD_FLDR`: a parameter is noted and passed on by `run()`. The engine's queue is emptied only while audio runs and drops what doesn't
  fit, so with the audio stopped the last value of a long drag got lost.
- `activate()` builds the engine anew if it has run, so nothing sounds on after a host's reset.
- `run()` replaces infinite and absurd samples.
- `HvMessageQueue.c`: the first 32 messages have their memory from the start, so `process()` doesn't allocate.
- `override/HeavyDPF_WSTD_FLDR_UI.cpp`: the question for the audio input, meant for DPF's own web page, is left out. Each control reports where
  its drag begins and ends. The original reported a begin only for a double click or the switch, and an end only from the last knob.
  A release of the mouse waits until ImGui has seen the movement before it, and what follows waits behind it, in order. In WebKit a drag quicker
  than one picture was lost.
  A drag of the same length changes a knob equally at every pixel density, as the original does at 100 %. It counted the pixels of the screen,
  so at 200 % its knobs turned twice as fast.
- `.gitmodules`: addresses with https, which need no account.

