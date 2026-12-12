"""Macro that turns every src/day_N.cpp in a year's folder into a runnable target."""

load("@rules_cc//cc:defs.bzl", "cc_binary")

def aoc_year():
    """Create a `day_N` cc_binary for each `src/day_N.cpp` in this package.

    The day's input (input_files/day_N.txt or input_files/dayN.txt) is bundled
    as runfiles and passed as the default argument, so `bazel run //2026:day_3`
    just works. Pass a different file to override it:
    `bazel run //2026:day_3 -- input_files/test.txt` (relative to where you run it).
    """
    for src in native.glob(["src/day_*.cpp"]):
        day = src[len("src/day_"):-len(".cpp")]
        inputs = native.glob(
            ["input_files/day_%s.txt" % day, "input_files/day%s.txt" % day],
            allow_empty = True,
        )
        cc_binary(
            name = "day_" + day,
            srcs = [src],
            deps = ["//common:file_loading"],
            data = inputs,
            args = ["$(rootpath %s)" % inputs[0]] if inputs else [],
        )
