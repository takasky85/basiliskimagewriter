// Checks the ESC ? detector. Build: g++ -I<macemu>/BasiliskII/src/Windows
#include "imagewriter_reply.h"
#include <cstdio>
#include <cstring>
#include <string>

static int failures = 0;

static void check(const char *name, const std::string &data, int expected)
{
	// Once in a single write, then one byte per write
	ImageWriterParser whole, split;
	int a = whole.feed((const unsigned char *)data.data(), data.size());
	int b = 0;
	for (unsigned char c : data) b += split.feed(&c, 1);
	if (a != expected || b != expected) {
		printf("FAIL %s: expected %d, got %d / %d\n", name, expected, a, b);
		failures++;
	} else {
		printf("ok   %s\n", name);
	}
}

int main()
{
	check("query alone (the real capture)", "\x1b?", 1);
	check("two queries", "\x1b?\x1b?", 2);
	check("plain text", "Hello?\r\n", 0);
	check("query after other commands", "\x1b" "c\x1b" "n\x1b?", 1);
	check("ESC ESC ?", "\x1b\x1b?", 1);
	check("graphics data hides ESC ?", "\x1bG0004\x1b?\x1b?", 0);
	check("query after graphics", "\x1bG0002ab\x1b?", 1);
	check("ESC S graphics", "\x1bS0002\x1b?\x1b?", 1);
	check("ESC g counts in eights", std::string("\x1bg001") + "\x1b?123456" + "\x1b?", 1);
	check("ESC V repeats one byte", "\x1bV0100\x1b\x1b?", 1);
	check("ESC R repeats one character", "\x1bR010x\x1b?", 1);
	check("zero length graphics", "\x1bG0000\x1b?", 1);
	check("broken count recovers", "\x1bG00\x1b?", 1);
	printf(failures ? "%d failed\n" : "all passed\n", failures);
	return failures ? 1 : 0;
}
