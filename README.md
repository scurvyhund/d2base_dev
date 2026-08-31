<p>Development directory for the <b>d2base</b> / <b>d2b</b> program:
decimal string -> hex and binary, using a 48&nbsp;MB lookup table of
multiples of 2^128 (<code>mult_128.h</code>).</p>

<p>See the <code>d2base.c</code> program header for a detailed explanation
of how the wrap-around conversion algorithm works.</p>

<p><b>Canonical source:</b> <code>d2base.c</code> (the GNUmakefile's input).
<code>latest-test.c</code> is byte-for-byte the same program &mdash; the two
files are token-identical and differ only in indentation.  Verified
2026-08-30 by fresh builds of both, differential-tested against the live
<code>d2b</code> binary over 716 values spanning 0 .. ((2^128)*980936)-1:
zero differences.</p>

<p><b>Disk footprint:</b> <code>mult_128.h</code> (47&nbsp;MB) and all
but one binary were removed 2026-08-30, taking this tree from 312&nbsp;MB
to 47&nbsp;MB.  Everything deleted is regenerable: <code>make</code>
rebuilds the table and the binary from scratch.  The original
hand-assembled table &mdash; the one copy that is <i>not</i> reproducible,
since the generator emits the corrected version &mdash; is archived at
<code>../_archive/</code>.</p>

<p><b>Binaries in this directory:</b><br/>
&nbsp;&nbsp;<code>latest-test</code> &mdash; what <code>~/bin/d2b</code>
points to.  Reproducible from either source.<br/>
&nbsp;&nbsp;<code>d2base</code>, <code>d2b-test</code> &mdash; same
behaviour, built with different gcc generations.<br/>
&nbsp;&nbsp;<code>latest</code> &mdash; <b>deleted 2026-08-30.</b>  It was
a stale gcc-13.3.1 build that no source on disk reproduced; numerically
correct, but padding hex to a fixed 36 digits where the current program
uses 32 (below 2^128) or 64 (at/above).  <code>make latest</code>
rebuilds the name from <code>d2base.c</code>.</p>

<hr/>

<p><b>The <code>d2h/</code> sub-directory is a DIFFERENT program</b>, not a
newer version of this one.  It replaces the 48&nbsp;MB
<code>mult_128.h</code> table with string arithmetic
(<code>calc_wrap_cnt_string</code>, <code>string_mod_power_of_2_128</code>),
keeping the same <code>Hex: 0x....</code> output format.  It is
<b>hex only</b> &mdash; binary conversion was never implemented there.
The markup files in that directory document its development.</p>

<p><b>The <code>final-d2h/</code> sub-directory is a THIRD program</b> and
the one <code>~/bin/d2h</code> now points at: pure string division, no
table, hex <i>and</i> binary, a different output format
(<code>Hex:</code> / <code>Bin:</code> on their own lines).  It is under
git as the <b>bigdec2hex</b> repo (gitlab / github / codeberg, scurvyhund,
branch master_dev) and its source is <code>dec2base.c</code>.</p>

<p>Full four-lineage map: <code>~/bin/src/README-d2x.txt</code>.</p>
