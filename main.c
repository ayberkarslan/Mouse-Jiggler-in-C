#include <stdio.h>
#include<unistd.h>
#include<libevdev/libevdev.h> //linux'un libevdev kütüphanesi. donanımları yöneten ana kütüphanemmiz.
#include<libevdev/libevdev-uinput.h> //bu donanımlar üzerinde yapılan io işlemleri için dahil ettik
#include<stdlib.h>
#include<time.h>

int main(void) {
   srand(time(NULL)); // bilgisayarın saatini baz alarak random sayılar üretiyoruz. aşağıdaki while döngüsünde rastgele koordinatlar üretmek için kullanacağız bunu.
   struct libevdev *mouse = libevdev_new(); //yeni bir donanım 'şey'i (her şey olabilir) tanıttığımızı belirtmek için bir struct oluşturduk
   struct libevdev_uinput *uidev; //bu donanım 'şey'ini biraz sonra uidev pointeri ile taşıyarak dev/uinput dosyasına olarak yazacağız.

   libevdev_set_name(mouse,"sanal mouse");//isim verdik

   libevdev_enable_event_type(mouse, EV_REL);//bağıl hareket eventi olduğunu söyledik. çünkü mouse'lar bağıl hareket yaparlar.bulundukları konuma göre belirli koordinatlara giderler.
   libevdev_enable_event_code(mouse,EV_REL,REL_X,NULL);
   libevdev_enable_event_code(mouse,EV_REL,REL_Y,NULL);
//ÖNEMLİ
   libevdev_enable_event_code(mouse, EV_KEY, BTN_LEFT, NULL);// DİKKAT! EĞER HYPRLAND KULLANIYORSANIZ.
   /*hyrpland kernel seviyesindeki uidev okumalarında daha titiz çalşıyor. hyprland kullanmıyorsanız bu satıra ihtiyaç kalmadan program çalışıyor
   ancak hyprland'da 'hyprctl device' komutu ile donanımlarınızı listelediğinizde bu komut olmadan sanal driverimiz güvenlik kontrolleri sebebiyle
   hyprland tarafından göz ardı ediliyor ve çalışmıyor.*/
//ÖNEMLİ
   //1- libevdev_set_id_bustype(mouse, BUS_USB);
   //2- libevdev_set_id_vendor(mouse, 0x1234);
   //3- libevdev_set_id_product(mouse, 0x5678);
   //sisteminizde çalışmazsa yine bu 3 satırı da kullanarak mouse'u tanıtmaya çalışabilirsiniz. bazen bazı sistemlerde hyrpland gibi titiz deneticiler olabiliyor. bustype, üretici ve ürün bilgileri vererek gerçek bir cihazmış gibi gösterebilirsiniz.

   libevdev_enable_event_type(mouse, EV_SYN);
   libevdev_enable_event_code(mouse, EV_SYN, SYN_REPORT, NULL);

   int code = libevdev_uinput_create_from_device(mouse, LIBEVDEV_UINPUT_OPEN_MANAGED, &uidev); // dev/uinput dosyasını başka C++ kütüphaneleri ile de açıp kendiniz manuel ekleme yapabilirsiniz ancak libevdev kütüphanesinde bunu bizim için yapan bir fonksiyon var zaten.
//bir de code değeri tuttuk. dosya açılmazsa aşağıdaki if bloğundan sebebini anlayacağız. genelde sudo yetkisi vermemekten dolayı hata olur.
   if (code < 0) {

perror("uinput dosyası oluşturulurken bir hata oluştu"); //perror fonksiyonu hata kodunu kernel'den alıp yazı karşılığını bize verecek(eğer hata olursa)

      return -1;
   }


   while (1) {
      int x = (rand() % 21) - 10;
      int y = (rand() % 21) - 10;

      // mouse'a yukarıda random ürettiğimiz x ve y sayılarını koordinat olarak gönderiyoruz.
      libevdev_uinput_write_event(uidev, EV_REL, REL_X, x);
      libevdev_uinput_write_event(uidev, EV_REL, REL_Y, y);


/*bu kısım da basma işlemi için örnek
      // bas (1)
      libevdev_uinput_write_event(uidev, EV_KEY, BTN_LEFT, 1);
      libevdev_uinput_write_event(uidev, EV_SYN, SYN_REPORT, 0);

      usleep(50000); // tıklama süresi

      // çek (0)
      libevdev_uinput_write_event(uidev, EV_KEY, BTN_LEFT, 0);
      libevdev_uinput_write_event(uidev, EV_SYN, SYN_REPORT, 0);
*/

      // hareketi onayladık. bittiğini söyledik. bu satır olmasa kernel işlem beklemeye devam eder.
      libevdev_uinput_write_event(uidev, EV_SYN, SYN_REPORT, 0);

      // terminale yazdıralım
      printf("mouse motion: x=%d, y=%d\n", x,y);

      // biraaz bekleme
      usleep(5000);


   }

return 0;
}