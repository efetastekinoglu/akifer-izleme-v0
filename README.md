# akifer-izleme-v0

# Kıyı Akiferi İzleme ve Tuzlu Su Girişimi Küçük Prototipi

Kıyı akiferlerindeki yeraltı suyu dinamiklerinin değişkenliğini ve tuzlu su geçişlerinin akiferlere verdiği zararları minimuma indirgemek amacıyla düşük maliyetle yüzeyden kurulabilen, çiftçilerin erken uyarıcı olarak kullanabileceği açık kaynaklı bir sistem mimarisidir. Bu yapı ile hem akiferdeki değişimleri takip ediyor hem de sulama pompasını akım alanında koruyoruz.

Bu çalışma herkesin serbestçe kullanıp geliştirebilmesi ve kimsenin üzerine patent ya da tekel koyamaması için GNU GPL v3.0 lisansı ile halka açık olarak yayınlanmıştır.

## 1. Sistem Mimarisi ve Akifer Gözlem Yöntemleri

Bu mimari tek bir sensöre veya tek bir kurulum şekline bağlı değildir. Kıyı akiferleri ve tarımsal sulama kuyuları aşağıdaki yöntemler ve sensör türevleri ile gözetlenebilir:

* **Yerin Altına Erişim ve Kurulum:** Mevcut sulama kuyusunun içine, gözlem kuyusuna ya da yerin altına indirilen bir boru içerisine hortum veya sensör sarkıtılarak ölçüm alınabilir. Sensör tamamen yüzeyde bırakılıp yerin altına sadece hava veya su dolu bir basınç hortumu indirilebilir ya da su geçirmez sensör doğrudan suyun içine daldırılabilir. Aynı kuyuda veya farklı derinliklere indirilen birden fazla boru ile tatlı su ve tuzlu su arasındaki geçiş sınırı katman katman izlenebilir.
* **Su Seviyesi ve Hidrolik Yük Ölçümü:** Diferansiyel, piezorezistif, kapasitif, gerinim ölçerli, havalandırmalı veya mutlak dalgıç basınç sensörleri kullanılabilir. Bunun yanında kuyu ağzından suya temas etmeden ölçüm yapan ultrasonik, lazer veya radar seviye sensörleri ile mekanik şamandıralı ve iletkenlik tabanlı seviye anahtarları da sisteme bağlanabilir.
* **Tuzluluk ve Su Kalitesi Ölçümü:** Elektriksel iletkenlik ve toplam çözünmüş katı madde ölçen TDS ve EC sensörleri, temassız indüktif iletkenlik probları, klorür gibi iyon seçici elektrotlar ve optik kırılma tabanlı tuzluluk sensörleri kullanılabilir. İhtiyaca göre bulanıklık, pH, çözünmüş oksijen ve oksidasyon indirgeme potansiyeli ölçen sensörler de sisteme eklenebilir.
* **Sıcaklık ve Hava Basıncı Ölçümü:** Su sıcaklığını takip etmek ve tuzluluk ile yoğunluk hesaplarını düzeltmek için dijital veya analog sıcaklık probları, termistörler ve termokupllar kullanılabilir. Yeraltındaki su basıncını hava basıncı değişimlerinden ayırmak için yüzeyde barometrik basınç, ortam sıcaklığı, nem ve diğer hava durumu sensörleri yer alır.
* **Pompa Koruma ve Debi Takibi:** Sulama pompasını aşırı akım, susuz çalışma veya tuzlu su çekme riskine karşı korumak için ACS712, akım trafosu, Hall etkili akım sensörleri, gerilim ölçerler ve devreyi kesen röle, kontaktör veya yarı iletken anahtarlar kullanılır. Çekilen su miktarını görmek için türbin, ultrasonik veya elektromanyetik akış sensörleri eklenebilir.
* **Kayıt ve Erken Uyarı:** Toplanan veriler mikrodenetleyici üzerinden hafıza kartına kaydedilebilir; eşik değer aşıldığında çiftçiye yüzeyde sesli veya ışıklı uyarı verilebilir ya da mobil hat, uzun menzilli radyo ve kablosuz ağ üzerinden uzaktan bildirim gönderilebilir.

## 2. v0.1

Projenin geliştirilen parametreleri ve sistemi ilk etapta hazırlık aşaması gereği v0.2 sürümüne saklanmıştır, bu yüzden aşamalı ilerleme kat etmekteyiz.

* **Pasif Sifon Mimarisi:** İlk tasarım aşamasında planlanan aktif pompayı koruma amaçlı kullanılacak röle ve ACS712 pompa sistemi, yaşanan teknik aksaklık yüzünden yerini pasif sifon mimarisi ile akıma bırakmıştır.
* **Çalışan Sensör Katmanı:** 10 saniyelik örnekleme periyodunda tuzlu su enjeksiyonundan 22 saniye sonra ilk cephe teması yakalanmış, 174. saniyede 222.2 ppm tepe değerine ulaşılmış ve ardından gelen sönümlenme eğrisi kayıpsız olarak kayıt altına alınmıştır. Su sıcaklığı ve hava basıncı verileri de aynı süreçte kararlı şekilde alınmıştır.
* **Mevcut Eksik:** Basınç sensörü hattındaki hava kaçağı nedeniyle su sütunu değişimleri bu ilk testte net okunamamıştır.

## 3. Yol Haritası

* **v0.2:** Basınç hattındaki sızdırmazlık sorununun çözülmesi, kalibrasyonun tamamlanması, saklanan parametre sisteminin eklenmesi ve tekrarlı tuzlu su kaması testlerinin kaydedilmesi.
* **v0.3:** Doğrulanan veriler üzerinde erken uyarı katmanının eklenmesi, pompa koruma sisteminin tekrar devreye alınması ve gerçek kuyu testleri.
