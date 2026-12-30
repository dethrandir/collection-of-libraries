# collection-of-libraries

> Bir demet küçük C/C++ kütüphanesi · 2025 · donmuş arşiv

*A small collection of C/C++ libraries, frozen in time (2025).*

2025 boyunca tek tek yazdığım, küçük ve tek işe odaklı kütüphaneler. Artık aktif kullanmıyorum ve bakımını da yapmıyorum; silmek yerine commit geçmişleriyle birlikte tek çatı altında, kendi imzamla saklamayı seçtim. Her kütüphane kendi `libs/<ad>/` klasöründe, özgün hâline en yakın biçimde duruyor.

**Bu bir bakım reposu değil.** Yeni özellik, issue veya PR beklenmez. Yüzeysel arşiv düzenlemeleri (eksik lisans/README, bariz derleme ve doküman hataları) dışında kod değiştirilmedi. Eski tekil repolar `private + archived` olarak bırakıldı.

## Katalog

| Kütüphane | Ne yapar | İlk commit | Commit | Menşei |
|---|---|---|---:|---|
| [cliopatra](libs/cliopatra) | Header-only CLI argüman ayrıştırıcı; çok dilli `true/false` desteği | 2025-06-24 | 30 | `dethrandir/cliopatra` |
| [kripton-core](libs/kripton-core) | Güvenli şifre üretimi ve entropi hesabı (`libsodium`) | 2025-06-26 | 14 | `dethrandir/kripton-core` |
| [hermesclip](libs/hermesclip) | Platformlar arası, header-only pano (clipboard) erişimi | 2025-06-27 | 11 | `dethrandir/hermesclip` |
| [localita](libs/localita) | Minimal yerelleştirme (i18n) sistemi | 2025-06-29 | 11 | `dethrandir/localita` |
| [minifetcher](libs/minifetcher) | Minimal, yapılandırılabilir CLI sistem bilgisi aracı | 2025-07-06 | 1 | `dethrandir/minifetcher` |
| [betterout](libs/betterout) | Header-only hafif loglama ve çıktı kütüphanesi | 2025-07-08 | 11 | `dethrandir/betterout` |
| [configura](libs/configura) | Basit yapılandırma / ayar yönetimi | 2025-07-09 | 5 | `dethrandir/configura` |
| [demet-fs](libs/demet-fs) | Küçük dosyaları tek pakette birleştiren dosya gruplama sistemi | 2025-10-08 | 5 | `dethrandir/demet-fs` |

Toplam: 8 kütüphane, 88 orijinal commit. Ayrıntılı menşei eşlemesi için [ARCHIVE-NOTES.md](ARCHIVE-NOTES.md).

## Lisans

Kök [LICENSE](LICENSE) **MIT** (`Bekir Efe Öztürk`) ve 7 kütüphaneyi kapsar. `libs/demet-fs/` kendi **GPL-3.0** lisansını korumuştur; kopya veya yeniden kullanımda o klasördeki lisans geçerlidir.

## İmza

Bekir Efe Öztürk · [@dethrandir](https://github.com/dethrandir) · Arşivlendi: 2026-12-30
