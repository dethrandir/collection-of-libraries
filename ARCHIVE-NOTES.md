# Archive notes

Menşei eşlemesi ve arşiv kaydı · 2026-12-30

Her kütüphane, özgün GitHub reposundan `git filter-repo --to-subdirectory-filter` ile kendi commit geçmişi korunarak taşındı. Commit'ler ilk commit tarihine göre kronolojik sırada birleştirildi.

| Özgün repo | Arşivdeki yol | Orijinal commit | İlk commit | Son durum |
|---|---|---:|---|---|
| `dethrandir/cliopatra` | `libs/cliopatra` | 30 | 2025-06-24 | private + archived |
| `dethrandir/kripton-core` | `libs/kripton-core` | 14 | 2025-06-26 | private + archived |
| `dethrandir/hermesclip` | `libs/hermesclip` | 11 | 2025-06-27 | private + archived |
| `dethrandir/localita` | `libs/localita` | 11 | 2025-06-29 | private + archived |
| `dethrandir/minifetcher` | `libs/minifetcher` | 1 | 2025-07-06 | private + archived |
| `dethrandir/betterout` | `libs/betterout` | 11 | 2025-07-08 | private + archived |
| `dethrandir/configura` | `libs/configura` | 5 | 2025-07-09 | private + archived |
| `dethrandir/demet-fs` | `libs/demet-fs` | 5 | 2025-10-08 | private + archived |

## Arşiv turunda yapılan yüzeysel düzenlemeler

- Eksik lisanslar eklendi: `configura`, `minifetcher` (MIT); eksik README eklendi: `minifetcher`.
- `cliopatra`: `CMakeLists.txt` var olmayan `src/Cliopatra.cpp` yerine header-only `INTERFACE` hedefi ve örnek hedefi kullandıyor; örnekteki ve README'deki `Cliopatra.h` / GPL-3.0 yanlışlıkları düzeltildi.
- `demet-fs`: GCC 15 ile `std::byte` dönüşümü hatası `static_cast<std::byte>` ile düzeltildi.
- Tek seferlik doğrulama: 7 CMake projesi yapılandırılıp derlendi; `hermesclip` başlığı `g++ -std=c++17 -fsyntax-only` ile doğrulandı. `kripton-core` için `libsodium`, `hermesclip` için Linux'ta `xclip`/`wl-clipboard` gerekir (kendi README'lerinde belgeli).

## Dış kapsam

`ccharts` (aktif geliştirilen büyük kütüphane), `c-basics` (kütüphane değil), `kartascript`/`ksci` ve diğer büyük projeler bu arşive alınmadı.
