# Yazılım Tedarik Zinciri Güvenliği: SBOM ve Risk Analizi

Ad Soyad: Emirhan Muhsin Mantarcı
Öğrenci No: 254410086
Ders: Bilgisayar Mühendisliğine Giriş

## 1. Amaç
Bu çalışmada, C dilinde yazılmış küçük bir örnek projenin bağımlılık
envanteri çıkarılmış, CycloneDX formatında bir SBOM (Yazılım Malzeme
Listesi) hazırlanmış ve bu envanterdeki bileşenlerin bilinen güvenlik
açıkları incelenmiştir.

## 2. Yöntem ve uygulama adımları
1. Dev-C++ ile, JSON okuyan küçük bir C projesi yazıldı (main.c).
2. Projeye dış kütüphane olarak cJSON 1.7.10 eklendi. Eski bir sürüm
   bilerek seçildi, çünkü eski sürümlerde bilinen açık bulma ihtimali
   yüksektir.
3. Projenin bağımlılık envanteri çıkarıldı.
4. Envanter, CycloneDX 1.5 formatında sbom.json dosyasına yazıldı.
5. cJSON 1.7.10 için bilinen güvenlik açıkları NVD, Debian, Ubuntu ve
   Red Hat güvenlik kayıtlarından araştırıldı.
6. Bulgular risk-ozeti.md dosyasında toplandı.
7. Rapor rapor.md dosyasıyla kaydedildi.

## 3. Elde edilen çıktılar
- sbom.json: CycloneDX formatında SBOM
- risk-ozeti.md: Zafiyet tablosu ve risk değerlendirmesi

## 4. Beklenen davranış ile bulguların karşılaştırılması

| Konu | Beklenen | Bulunan |
|---|---|---|
| Bağımlılık sayısı | Küçük bir kütüphane olduğu için az sayıda bağımlılık | 1 doğrudan bağımlılık, dolaylı bağımlılık yok. Beklenen ile uyumlu |
| Kütüphanenin güvenliği | Yaygın kullanılan bir kütüphane olduğu için büyük sorun beklenmiyordu | 5 bilinen açık bulundu, 3'ü kritik (CVSS 9.8). Beklenenden kötü |
| Açıkların etkisi | Açık varsa proje de risk altında olmalı | Proje yalnızca sabit bir metin okuduğu için gerçek risk teorik puandan düşük. Kısmen farklı |
| Çözüm | Güncelleme ile giderilebilmeli | 1.7.19 sürümü tüm açıkları kapatıyor. Beklenen ile uyumlu |

Özetle: Beklenti, popüler bir kütüphanenin güvenli olduğu yönündeydi.
Sonuçlar, popüler olmanın güvenli olmak anlamına gelmediğini ve sürüm
numarasının çok önemli olduğunu gösterdi.

## 5. Sınırlılıklar
- C dilinde Python'daki pip ya da JavaScript'teki npm gibi bir paket
  yöneticisi yoktur. Bu yüzden CycloneDX'in otomatik araçları projeye
  bakıp envanteri kendiliğinden çıkaramaz. Envanter ve SBOM elle
  hazırlanmıştır, bu da insan hatası riskini artırır.
- Derleyici (TDM-GCC) ve C standart kütüphanesi envantere eklenmemiştir.
  Gerçek bir SBOM'da bunlar da yer almalıdır.
- Zafiyet taraması otomatik bir araçla değil, elle yapılmıştır. Bu
  nedenle bazı açıklar gözden kaçmış olabilir.
- NVD bazı açıklar için henüz kendi CVSS puanını vermemiştir. Puanlar
  diğer güvenlik kaynaklarından alınmıştır ve kaynaklar arasında fark
  olabilir.
- SBOM yalnızca hazırlandığı andaki durumu gösterir. Yeni açıklar
  sonradan çıkabilir.
- Bir açığın var olması, o açığın bu projede istismar edilebilir
  olduğu anlamına gelmez. Bu çalışmada açıkların projedeki gerçek
  etkisi kodu çalıştırarak test edilmemiştir.

## 6. Çıkarımlar
1. **Kütüphane sürümü güvenliği doğrudan etkiler.** Aynı kütüphanenin
   eski sürümü kritik açıklar taşırken, yeni sürümü bu açıkları
   içermiyor. Bağımlılıkların güncel tutulması basit ama etkili bir
   savunmadır.
2. **Envanter olmadan risk yönetilemez.** Hangi kütüphanenin hangi
   sürümünün kullanıldığı yazılı değilse, yeni bir açık duyulduğunda
   projenin etkilenip etkilenmediği anlaşılamaz. SBOM bu soruyu hızlıca
   yanıtlamayı sağlar.
3. **C gibi paket yöneticisi olmayan dillerde tedarik zinciri riski
   daha yüksektir.** Kütüphane dosyaları projeye elle kopyalandığı için
   güncelleme takibi unutulabilir. Bu tür projelerde envanteri güncel
   tutmak ayrı bir disiplin gerektirir.
4. **Zafiyet puanı tek başına karar vermek için yeterli değildir.**
   Bir açığın projeye etkisi, kütüphanenin projede nasıl kullanıldığına
   bağlıdır.

## 7. Sonuç
Çalışma sonunda cJSON 1.7.10 sürümünün bilinen kritik açıklar taşıdığı
görülmüş ve en az 1.7.19 sürümüne geçilmesi önerilmiştir. SBOM
hazırlamak ve düzenli taramak, yazılım tedarik zinciri güvenliğinin
temel adımlarından biridir.