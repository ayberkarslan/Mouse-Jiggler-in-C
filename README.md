# Mouse Jiggler in C

Linux üzerinde libevdev kütüphanesini öğrenmek ve sanal bir donanım oluşturmanın mantığını kavramak için yazdığım ufak bir proje. 

Program, /dev/uinput üzerinden sisteme sahte bir cihaz (bu örnekte bir mouse) tanıtıyor ve belirli aralıklarla rastgele koordinatlar göndererek mouse'ın hareket etmesini sağlıyor.



# libevdev nedir?

libevdev, Linux kernel seviyesindeki giriş cihazları için kullanılan bir wrapper kütüphanesidir. 
Çekirdekten gelen ham sinyalleri anlamlı verilere dönüştürmemizi veya tam tersi, yazılımsal olarak kernel seviyesine sanal sinyaller göndermemizi sağlar. 
Bu projede, fiziksel bir mouse takılı olmasa bile kernel'a "yeni bir donanım eklendi" bilgisini bu kütüphane üzerinden iletiyoruz.


!! Hyprland gibi Wayland kompozitörlerinde sanal cihazın reddedilmemesi için tıklama yeteneği (BTN_LEFT) eklenmesi gerekiyor.
!libevdev kütüphanesi kernel seviyesinde çalıştığı için sudo yetkisi gerekiyor
