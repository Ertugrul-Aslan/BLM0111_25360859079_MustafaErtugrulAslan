# Malzeme Mühendisliği Laboratuvarı Isıl Deney Simülasyonu (C)

**Ders:** BLM101 Bilgisayar Mühendisliğine Giriş  
**Bölüm:** Bursa Teknik Üniversitesi — Bilgisayar Mühendisliği  
**Hazırlayan:** Mustafa Ertuğrul Aslan — 25360859079

---

## 1. Proje Hakkında
Bu proje, bir malzeme mühendisinin laboratuvar ortamında **8 farklı malzeme** (Alüminyum, Bakır, Demir, Gümüş, Altın, Kurşun, Titanyum ve Cam) üzerinde **9 temel ısıl deneyi** gerçekleştirmesini simüle eden konsol tabanlı bir C uygulamasıdır. Program, her deney sonucunda düzenli bir **Deney Tutanağı** oluşturur, fiziksel yorumlar üretir ve en yüksek ile en düşük sonucu veren malzemeleri belirler.

### Simülasyonda Yer Alan Deneyler
1. **Isı Miktarı Deneyi** ($Q = m \cdot c \cdot \Delta T$)
2. **Sıcaklık Değişimi Deneyi** ($\Delta T = \frac{Q}{m \cdot c}$)
3. **Kütle Ölçüm Deneyi** ($m = \rho \cdot V$)
4. **Isı Sığası Deneyi** ($C = \rho \cdot V \cdot c$)
5. **Boyca Uzama Deneyi** ($\Delta L = L_0 \cdot \alpha \cdot \Delta T$, $L = L_0 + \Delta L$)
6. **Hacimce Genleşme Deneyi** ($\Delta V = V_0 \cdot 3\alpha \cdot \Delta T$)
7. **Isı İletimi Deneyi** ($P = \frac{k \cdot A \cdot (T_1 - T_2)}{d}$)
8. **Isıtıcı Süresi Deneyi** ($t = \frac{m \cdot c \cdot \Delta T}{P}$)
9. **Isıl Denge (Kalorimetre) Deneyi** ($T_{\text{son}} = \frac{m_1 c T_1 + m_2 c_{\text{su}} T_2}{m_1 c + m_2 c_{\text{su}}}$)

---

## 2. Klasör Yapısı ve Teknik Özellikler
```text
├── src/
│   └── main.c         # Ana C kaynak kodu
├── rapor.pdf          # Proje raporu ve ekran çıktıları
└── README.md          # Proje dokümantasyonu
```

* **Paralel Diziler:** `struct` kullanılmadan aynı indis sırasına sahip sabit diziler kullanılmıştır.
* **Saf Pointer Aritmetiği:** Tüm dizi erişimleri köşeli parantez yerine `*(dizi + i)` gösterimiyle gerçekleştirilmiştir.
* **Dinamik Bellek Yönetimi:** Her deneyde 8 elemanlı sonuç dizisi `malloc()` ile ayrılır, `NULL` kontrolü yapılır ve işlem sonunda `free()` ile belleğe iade edilir.
* **Girdi Doğrulama:** Negatif olamayan fiziksel büyüklükler `if` veya `fabs()` kullanılmadan **ternary operatörü (`?:`)** ile mutlak değere çevrilir; sıfıra bölme durumları program çökmeden yakalanır.

---

## 3. Derleme ve Çalıştırma
Standart bir C derleyicisi (`gcc` veya `clang`) ile harici kütüphane gerektirmeden derlenebilir:

```bash
gcc src/main.c -o laboratuvar_simulasyonu
./laboratuvar_simulasyonu
```
*(Windows ortamında çalıştırmak için `laboratuvar_simulasyonu.exe` dosyasını başlatabilirsiniz.)*
