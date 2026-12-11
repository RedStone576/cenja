# Çenja 

Read as senja, meaning dusk, but really i wrote this at 4AM UTC+7.

The "C" is for Cecilia, and C.

Basically a CLI file explorer for your notes. In a calendar grid view.

```
December 2026
Mo Tu We Th Fr Sa Su
    1  2  3  4  5  6
 7  8  9 10 11 12 13
14 15 16 17 18 19 20
21 22 23 24 25 26 27
28 29 30 31

──────────────────────────────────

Saturday, 12 December 2026
2026-12-12a.md

hello
```
- `{yyyy-mm-dd}a.md` means you created that note on that same day
- `{yyyy-mm-dd}b.md` means you created that note late
- `{yyyy-mm-dd}c.md` means you created that note for the future

You could move around with `hjkl` or arrows.

## Building
Requirements:
- C11, but i think C99 should work too
- Make
- ncurses-devel
- good text editor, for ex: helix

```sh
make run
```

## License
Distributed under the [Artistic License 2.0](https://www.perlfoundation.org/artistic-license-20.html).
