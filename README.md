# Atalay Gömülü Yazılım

![Atalay Gömülü Yazılım Banner](assets/banner.png)

![Platform](https://img.shields.io/badge/Platform-STM32-blue)
![Language](https://img.shields.io/badge/Language-C-org)
![Framework](https://img.shields.io/badge/Framework-STM32%20HAL-green)
![License](https://img.shields.io/badge/License-MIT-yellow)

## 📌 Hakkında
Bu depo, **STM32** mikrodenetleyicileri ve **HAL (Hardware Abstraction Layer)** kütüphanesi kullanılarak geliştirilmiş popüler sensör ve modül sürücülerini içeren kapsamlı bir kütüphane koleksiyonudur. 

Gömülü sistemler alanında çalışan geliştiriciler için hazır, test edilmiş ve entegre edilmesi kolay çözümler sunmayı amaçlamaktadır.

## 🚀 İçerik / Modüller
Aşağıdaki sensör ve bileşenler için C kütüphaneleri mevcuttur:

| Modül | Açıklama |
| :--- | :--- |
| **ADXL345** | 3 Eksen İvmeölçer |
| **BME280** | Sıcaklık, Nem ve Basınç Sensörü |
| **BMP180** | Barometrik Basınç Sensörü |
| **BMP280** | Barometrik Basınç Sensörü |
| **FatFs_SD** | SD Kart Dosya Sistemi Entegrasyonu |
| **GPS** | Standart GPS Veri Okuma |
| **LwGPS** | Hafif Ağırlıklı GPS Parser |
| **Keypad** | Matris Keypad Sürücüsü |
| **LCD** | Karakter LCD Sürücüsü |
| **LoRa** | E32-TTL-100 Uzun Mesafe Kablosuz Haberleşme Sürücüsü (UART + M0/M1/AUX) |
| **Membran** | Membran Tuş Takımı |
| **MPU6050** | 6 Eksen İvmeölçer, Jiroskop ve Sıcaklık Sensörü (Dinamik Ölçekleme) |
| **MS5611** | Yüksek Hassasiyetli Basınç Sensörü |
| **NRF24** | 2.4GHz Kablosuz Haberleşme Modülü |
| **SSD1306** | OLED Ekran Sürücüsü (I2C/SPI) |

## 🛠 Kullanım Gereksinimleri
Bu kütüphaneleri kullanmak için aşağıdaki araçlara ve bilgi birikimine ihtiyacınız olabilir:
- **STM32CubeIDE** veya **Keil uVision**
- **STM32 HAL Kütüphanesi**
- C Programlama Dili bilgisi

## 📥 Kurulum & Entegrasyon
1. Bu repoyu bilgisayarınıza klonlayın:
   ```bash
   git clone https://github.com/bahattinyunus/atalay_gomuluyazilim.git
   ```
2. Kullanmak istediğiniz sensörün klasörünü (örneğin `adxl345`) projenizin kaynak (`Src`) ve başlık (`Inc`) klasörlerine kopyalayın.
3. İlgili `.c` dosyasını derleyicinize (build path) ekleyin.
4. `main.c` dosyanızda ilgili başlık dosyasını include edin:
   ```c
   #include "adxl345.h"
   ```
5. İlgili `Init` fonksiyonunu çağırarak sensörü başlatın.

## 🤝 Katkıda Bulunma
Katkılarınızı bekliyoruz! Hata düzeltmeleri, yeni sensör eklemeleri veya belge iyileştirmeleri için lütfen bir **Pull Request** gönderin. Lütfen katkıda bulunmadan önce `CONTRIBUTING.md` dosyasını inceleyin.

## 📄 Lisans
Bu proje **MIT Lisansı** altında lisanslanmıştır. Daha fazla bilgi için `LICENSE` dosyasına bakabilirsiniz.

---
*Bu kütüphane geliştiricilere yardımcı olmak amacıyla açık kaynak olarak paylaşılmıştır.*

---

<!-- ARAT-DYNAMICS-BRAND -->
<div align="center">

<h3>Atalay Gömülü Yazılım — SİSTEM TASARIMI</h3>

<p>
  <i>Disiplinler arası sistem düşüncesi ve ileri teknoloji odağında geliştirilen proje.</i>
</p>

<p>
  <a href="https://github.com/ARAT-DYNAMICS">
    <img src="https://img.shields.io/badge/ARAT_DYNAMICS-ENGINEERING-0B1F3A?style=for-the-badge" alt="Arat Dynamics Engineering" />
  </a>
  <a href="https://github.com/bahattinyunus/atalay_gomuluyazilim#readme">
    <img src="https://img.shields.io/badge/PROJECT%20FOCUS-S%C4%B0STEM%20TASARIMI-C8102E?style=for-the-badge" alt="PROJECT FOCUS: SİSTEM TASARIMI" />
  </a>
  <a href="LICENSE">
    <img src="https://img.shields.io/badge/OPEN_SOURCE-ARAT_DYNAMICS-1E293B?style=for-the-badge" alt="Open source by Arat Dynamics" />
  </a>
</p>

<p>
  <strong>Building What Comes Next</strong><br/>
  <sub>Tasarım &amp; Mühendislik: <a href="https://github.com/ARAT-DYNAMICS"><strong>Arat Dynamics</strong></a> &nbsp;·&nbsp; <a href="https://github.com/bahattinyunus"><strong>Bahattin Yunus ÇETİN</strong></a></sub>
</p>

<p>
  <sub><a href="https://github.com/bahattinyunus/atalay_gomuluyazilim#readme">↑ Başa Dön</a></sub>
</p>

</div>
<!-- /ARAT-DYNAMICS-BRAND -->
