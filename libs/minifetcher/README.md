> Menşei: `dethrandir/minifetcher` (private arşiv) · [collection-of-libraries](https://github.com/dethrandir/collection-of-libraries) içine geçmişiyle taşındı.

# minifetcher

A minimal, customizable CLI system-info fetcher written in C++17. On first run it creates `~/.config/minifetcher/config.cfg` and prints the sections enabled there (`osname`, and other keys handled by `FetchUtils`).

## Build

```bash
cmake -S . -B build
cmake --build build
./build/minifetcher
```

## License

MIT — see [LICENSE](LICENSE).
