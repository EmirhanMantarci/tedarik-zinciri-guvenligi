# Yazılım Tedarik Zinciri Güvenliği: SBOM ve Risk Analizi

Ad Soyad: Emirhan Muhsin Mantarcı
Öğrenci No: 254410086
Ders: Bilgisayar Mühendisliğine Giriş

## Proje hakkında
C dilinde yazılmış küçük bir örnek projenin bağımlılık envanteri
çıkarılmış, CycloneDX formatında SBOM hazırlanmış ve bağımlılığın
bilinen güvenlik açıkları incelenmiştir.

## Dosyalar
| Dosya | Açıklama |
|---|---|
| main.c | Örnek proje (JSON okuyan küçük program) |
| cJSON.c, cJSON.h | Kullanılan dış kütüphane (cJSON 1.7.10) |
| sbom.json | CycloneDX 1.5 formatında SBOM |
| risk-ozeti.md | Bulunan güvenlik açıkları ve risk özeti |
| rapor.md | Yöntem, bulgular, sınırlılıklar ve çıkarımlar |

## Nasıl çalıştırılır
1. Dev-C++ ile projeyi açın.
2. F11 tuşu ile derle ve çalıştırın.
3. Ekranda "Ad: Emirhan" çıktısı görülür.

## Kısa sonuç
cJSON 1.7.10 sürümünde 5 bilinen açık bulundu, 3'ü kritik (CVSS 9.8).
Çözüm: en az 1.7.19 sürümüne yükseltmek.



## Yazdığım kod (main.c):

```

#include <stdio.h>     // printf kütüphanesi
#include "cJSON.h"     // json dosyalarını okuyan kütüphane

int main() {

    const char *metin = "{\"ad\":\"Emirhan\",\"yas\":19}"; // bilgi içeren bir yazı

    cJSON *json = cJSON_Parse(metin); // yazıyı kütüphaneye gönderdik

    cJSON *ad = cJSON_GetObjectItem(json, "ad"); // ad bilgisini çektik

    printf("Ad: %s\n", ad->valuestring);

    cJSON_Delete(json); // hafızayı temizledik

    return 0;
}


Bu kod, hazır cJSON kütüphanesini kullanarak bir JSON metninden ad bilgisini okur ve ekrana yazar.
