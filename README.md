# EFI64-DOS Shared boot interfaces

Contains the [boot handoff](include/bootinfo.h) and [menu parser](include/blcfg.h). The serial driver lives in `drivers/sys/dev/uart`. Rebuild the loaders and kernel together when changing the handoff layout.

## Workspace build

This repository is part of the [EFI64-DOS organization](https://github.com/EFI64-DOS). Follow the [workspace clone instructions](https://github.com/EFI64-DOS/system#clone-the-workspace) and [build prerequisites](https://github.com/EFI64-DOS/system#build). Keep `shared/` alongside `system/` and run the following commands from their parent directory.

```sh
cmake -S system -B cmake-build-debug -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE="$PWD/system/x86_64-efi-toolchain.cmake"
cmake --build cmake-build-debug --target bootdisk bootiso -j4
```

## License

Original EFI64-DOS contributions use [GPL-2.0-only OR GPL-3.0-or-later](LICENSE).
