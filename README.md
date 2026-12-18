# LibreSCE SDK

An SDK for making homebrew and payloads for jailbroken PS4 and PS5 consoles,
using a stock LLVM/Clang toolchain. It is not affiliated with Sony.

## Install
You'll need LLVM, Clang and LLD: version 21 or later. Then, just run:
```sh
make PLATFORM=ps5-homebrew
sudo make PLATFORM=ps5-homebrew install
```

The SDK ends up in `/opt/ps5-homebrew-sdk`, or where `DESTDIR` says. For the
PS4, use `PLATFORM=ps4-homebrew`. Both can be built from the same folder.

To make payloads for an ELF loader such as elfldr instead, use
`PLATFORM=ps4-payload` or `PLATFORM=ps5-payload`. They install the SDK in
`/opt/ps4-payload-sdk` or `/opt/ps5-payload-sdk`. C++ payloads also need the
package `libcxx` from pacbrew.

## Usage
Have a look at the samples for the [PS4](samples/ps4-homebrew) and
[PS5](samples/ps5-homebrew).
With CMake, for example:
```sh
/opt/ps5-homebrew-sdk/bin/prospero-cmake -S samples/ps5-homebrew/hello_cmake -B build
make -C build
```

To run a payload, send it to an ELF loader on the console. What it prints shows
up in the terminal:
```sh
/opt/ps5-payload-sdk/bin/prospero-deploy -h <address of the console> hello.elf
```

## Source code
Much of the libc and all headers come from other projects. They are in folders
named after the project and its version, e.g. `libc/freebsd-11.4`, with the
same paths as in the original. Everything else is our own code:

| Folder | Contents |
| --- | --- |
| `libc/` | our own code for all platforms |
| `libc/ps4/`, `libc/ps5/` | our own code for one console only |
| `libc/<platform>/` | our own code for one platform, or a link to that of another |
| `libc/include/` | stand-ins for private headers of the other projects |
| `libc/<project>-<version>/` | imported code |
| `include/ps4/` | headers that FreeBSD 9.3 lacks, linked from FreeBSD 11.4 |
| `include/<platform>/` | our own headers for payloads |
| `include/<project>-<version>/` | imported headers |

The imported files come from:

| Project | Source |
| --- | --- |
| FreeBSD 9.3, headers | [base.txz](http://ftp-archive.freebsd.org/pub/FreeBSD-Archive/old-releases/amd64/9.3-RELEASE/base.txz) |
| FreeBSD 9.3, libc | [freebsd-src](https://github.com/freebsd/freebsd-src), commit `b06b7e647fe7` |
| FreeBSD 11.4, headers | [base.txz](http://ftp-archive.freebsd.org/pub/FreeBSD-Archive/old-releases/amd64/11.4-RELEASE/base.txz) |
| FreeBSD 11.4, libc | [freebsd-src](https://github.com/freebsd/freebsd-src), commit `d106002967ef` |
| FreeBSD 13.1 | [freebsd-src](https://github.com/freebsd/freebsd-src), commit `39b281c29965` |
| LLVM 20.1.8 | [llvm-project](https://github.com/llvm/llvm-project), tag `llvmorg-20.1.8` |
| musl 1.2.5 | [musl](https://git.musl-libc.org/git/musl), tag `v1.2.5` |
| NetBSD 8.0 | [src](https://github.com/NetBSD/src), commit `27fc019faf8a` |

Most of it is from FreeBSD, as the consoles are based on it. The exceptions are:
- `fnmatch()` is from musl, as that of FreeBSD does not know classes such as
  `[[:digit:]]`.
- `gmtime()` is from musl, as that of FreeBSD comes with its own time zones.
- `getline()` is from NetBSD, as that of FreeBSD needs its own `FILE` struct.

When changing an imported file, say why in a comment that starts with `SCE:`.
In headers, changes go inside `#ifdef __SCE__`.

## License
GPL-3.0-or-later, see [LICENSE](LICENSE). Imported files have their own
licenses.
