# Risk Özeti

1. Proje bilgileri:
- Proje adı: ornek-proje
- Dil ve araç: C dili, Dev-C++ (TDM-GCC 4.9.2)
- Projenin işlevi: Küçük bir JSON metnini okuyup içindeki "ad" bilgisini ekrana yazar
- SBOM dosyası: sbom.json (CycloneDX 1.5 formatı)

## 2. Bağımlılık envanteri

| Bileşen | Sürüm | Tür | Lisans | Kaynak |
|---|---|---|---|---|
| cJSON | 1.7.10 | Kütüphane (doğrudan bağımlılık) | MIT | github.com/DaveGamble/cJSON |

- Toplam bileşen sayısı: 1
- Doğrudan bağımlılık: 1
- Dolaylı (transitive) bağımlılık: 0
- Lisans riski: Yok (MIT lisansı serbest kullanıma izin verir)
- Not: Derleyici (TDM-GCC) ve C standart kütüphanesi de projeye dahildir
  ancak bu çalışmada envantere eklenmemiştir.

## 3. Bulunan güvenlik açıkları

| CVE | CVSS | Önem | Açıklama | Düzeltilen sürüm |
|---|---|---|---|---|
| CVE-2019-11835 | 9.8 | CRITICAL | Çok satırlı yorumlarda sınır dışı bellek erişimi | 1.7.11 |
| CVE-2019-11834 | 9.8 | CRITICAL | Metindeki \x00 karakteriyle sınır dışı bellek erişimi | 1.7.11 |
| CVE-2025-57052 | 9.8 | CRITICAL | JSON işaretçisinde dizi indeksi kontrol hatası | 1.7.19 |
| CVE-2023-53154 | 2.9 - 5.5 | LOW / MEDIUM | Özel hazırlanmış JSON ile bellekte fazla okuma | 1.7.18 |
| CVE-2023-26819 | 2.9 | LOW | Çok büyük sayı içeren JSON ile servis dışı bırakma (DoS) | 1.7.19 |

## 4. Özet sayılar
- Toplam zafiyetli bileşen: 1 / 1 (bileşenin tamamı etkileniyor)
- Toplam bulunan açık: 5
- Kritik (9.8): 3
- Orta: 1 (kaynağa göre düşük de olabilir)
- Düşük: 1

## 5. Risk değerlendirmesi
cJSON 1.7.10 sürümü, kritik seviyede (CVSS 9.8) üç bilinen güvenlik açığı
içermektedir. Bu açıklar bellek sınırlarının dışına erişime yol açabildiği
için program çökmesine ya da veri sızmasına neden olabilir ve bu da saldırganların isim ve yaşımızı girdiğimiz bu programa erişebilmesi demektir.

Ancak bu projedeki gerçek risk, açıkların teorik puanından daha düşük olabilir:
- Proje yalnızca kendi içindeki sabit bir metni okumaktadır, dışarıdan
  kullanıcı verisi almamaktadır.Buna rağmen, proje ileride dışarıdan veri okuyacak şekilde geliştirilirse bu açıklar gerçek risk haline gelir.

- CVE-2025-57052, cJSON_Utils.c dosyasındaki JSON işaretçisi özelliğiyle
  ilgilidir. Bu projede o dosya kullanılmamaktadır.


## 6. Önerilen çözüm
cJSON kütüphanesinin en az 1.7.19 sürümüne yükseltilmesi tüm bu açıkları
kapatır. Yükseltme için yeni sürümdeki cJSON.c ve cJSON.h dosyaları indirilip
projedeki eski dosyaların yerine konmalı, sbom.json dosyasındaki sürüm
numarası da güncellenmelidir.

## 7. Notlar ve sınırlılıklar
- NVD, bazı açıklar için henüz kendi CVSS puanını yayınlamamıştır. Bu nedenle
  puanlar Ubuntu, Red Hat, SUSE gibi diğer güvenlik kaynaklarından alınmıştır.
  Kaynaklar arasında puan farkı olabilir (örneğin CVE-2023-53154).
- Tarama otomatik bir araçla değil, CVE veritabanları üzerinden elle
  yapılmıştır.
- Tarama tarihi: 13 Aralık 2026. Yeni açıklar sonradan çıkabilir.

## 8. Kaynaklar
- NVD: nvd.nist.gov (CVE-2019-11834, CVE-2019-11835, CVE-2023-26819,
  CVE-2025-57052)
- Debian Security Tracker: security-tracker.debian.org
- Ubuntu Security: ubuntu.com/security
- Red Hat Security: access.redhat.com/security