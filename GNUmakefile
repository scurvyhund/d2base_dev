# d2base / d2b -- decimal string -> hex + binary via the mult_128 table.
#
# mult_128.h (~47 MB) is NOT in git.  Regenerate it first:
#     ./gen_mult_128.py > mult_128.h
#
# -Wpedantic is deliberately omitted: this program uses gcc's __int128
# extension, so pedantic warnings there are noise, not signal.

CC     = gcc
CFLAGS = -gdwarf-5 -Wall -Wextra -std=c11

# 'latest-test' is the binary ~/bin/d2b points at -- build this one.
all: latest-test

latest-test: latest-test.c mult_128.h
	$(CC) $(CFLAGS) -o $@ latest-test.c

# 'latest' is the historical target name.  d2base.c and latest-test.c
# are token-identical, so the two binaries differ only by build.
latest: d2base.c mult_128.h
	$(CC) $(CFLAGS) -o $@ d2base.c

mult_128.h: gen_mult_128.py
	./gen_mult_128.py > $@

clean:
	-rm -f ./*.o

.PHONY: all clean
