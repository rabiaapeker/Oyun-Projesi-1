#include <raylib.h>
#include <stdio.h>
#define GENISLIK 500
#define YUKSEKLIK 600
#define MEYVE_SAYISI 5
#define BOMBA_SAYISI 50//en az 50 bomba oluşsun
#define FARKLI_MEYVE_TURU 5//ELİMİZDEKİ 5 FARKLI GÖRSEL İÇİN
typedef struct nesne{
   Rectangle konum;
   Color renk;
   bool aktif;
   Color bombarenk;
   int tip;//0,1,2,3,4 değerlerinden birini alacak

   
   
}Nesne;

typedef struct oyun{
   Nesne oyuncu;
   Nesne meyveler[MEYVE_SAYISI];
   Nesne bombalar[BOMBA_SAYISI];
   bool oyunDurumu;
   int skor;   
   Sound puanSesi;
   Sound bombaSesi;
   Texture2D bombaResmi;
   Texture2D sepetResmi;
   Texture2D arkaPlan;
   int enYuksekSkor;

}Oyun;

void oyuncuGuncelle(Oyun* oyun){
    if(IsKeyDown(KEY_LEFT))
       oyun->oyuncu.konum.x -= 6;
    if(IsKeyDown(KEY_RIGHT))
       oyun->oyuncu.konum.x += 6;
    if(oyun->oyuncu.konum.x < 0)
       oyun->oyuncu.konum.x = 0;
    if(oyun->oyuncu.konum.x > GENISLIK - oyun->oyuncu.konum.width)
       oyun->oyuncu.konum.x = GENISLIK - oyun->oyuncu.konum.width; ;

}

void oyuncuCizdir(Oyun* oyun){
   DrawTexturePro(oyun->sepetResmi,(Rectangle){0,0,(float)oyun->sepetResmi.width,(float)oyun->sepetResmi.height},oyun->oyuncu.konum,(Vector2){0,0},0.0f,WHITE);
}

void oyuncuBaslat(Oyun* oyun){
   oyun->oyuncu.konum= (Rectangle) {GENISLIK/2-80,500,100,90};
}

void meyveOlustur(Oyun* oyun){
   int rastgele = GetRandomValue(0, 100);
   if(rastgele < 2){
      
      for(int i=0; i < MEYVE_SAYISI; i++){
         if(!oyun->meyveler[i].aktif){
            //Meyve oluştur
            oyun->meyveler[i].konum=(Rectangle){GetRandomValue(0,GENISLIK-70),-70,70,70};
            oyun->meyveler[i].aktif=true;
            oyun->meyveler[i].tip=GetRandomValue(0,FARKLI_MEYVE_TURU-1);//0-4 arası seçim
            break;
         }

      }
   }
}

void meyveGuncelle(Oyun* oyun){
   for(int i=0;i < MEYVE_SAYISI; i++){
      if(oyun->meyveler[i].aktif){
         oyun->meyveler[i].konum.y +=5;
         if(oyun->meyveler[i].konum.y > YUKSEKLIK){
            oyun->meyveler[i].aktif = false;
            
         }
      }
   }

}

void meyveCizdir(Oyun* oyun,Texture2D resimler[]){
   for(int i=0; i < MEYVE_SAYISI; i++){
      if(oyun->meyveler[i].aktif){
         int tur=oyun->meyveler[i].tip;
         DrawTexturePro(resimler[tur],(Rectangle){0,0,(float)resimler[tur].width,(float)resimler[tur].height},oyun->meyveler[i].konum,(Vector2){0,0},0.0f,WHITE);
      }
   }
}
bool meyvecarpismaAlgilama(Oyun* oyun){
   for(int i=0;i < MEYVE_SAYISI; i++){
       if(oyun->meyveler[i].aktif && CheckCollisionRecs(oyun->oyuncu.konum,oyun->meyveler[i].konum)){
         oyun->meyveler[i].aktif = false;
         oyun->skor +=50;
         PlaySound(oyun->puanSesi);
         
         return true;
       }
       
            
   }
   
  return false;
}
void puanYazdir(Oyun* oyun) {
    char metin[50];
    sprintf(metin, "Skor: %d  |  Rekor: %d", oyun->skor, oyun->enYuksekSkor);
    DrawText(metin, 10, 10, 20, WHITE);
}
   
void bombaOlustur(Oyun* oyun){ 
   if(GetRandomValue(0,110)<1){
      for(int i=0; i < BOMBA_SAYISI; i++){
         if(!oyun->bombalar[i].aktif){
            //Bomba oluştur
            Nesne* bomba = &oyun->bombalar[i];
            bomba->konum.width = 70;
            bomba->konum.height = 70;
            bomba->konum.x = GetRandomValue(0,GetScreenWidth()-70);
            bomba->konum.y = -150;
            bomba->aktif = true;
           
               break;
            
         }

      }
   }
}
void bombaGuncelle(Oyun* oyun){
   for(int i=0;i < BOMBA_SAYISI; i++){
      if(oyun->bombalar[i].aktif){
         oyun->bombalar[i].konum.y +=5;
         if(oyun->bombalar[i].konum.y > YUKSEKLIK){
            oyun->bombalar[i].aktif = false;
         }
      }
   }

}
void bombaCizdir(Oyun* oyun){
   for(int i=0; i < BOMBA_SAYISI; i++){
      if(oyun->bombalar[i].aktif){
         DrawTexturePro(oyun->bombaResmi,(Rectangle){0,0,(float)oyun->bombaResmi.width,(float)oyun->bombaResmi.height},oyun->bombalar[i].konum,(Vector2){0,0},0.0f,WHITE);
      }
   }
}

bool bombacarpismaAlgilama(Oyun* oyun)
{
   for(int i=0;i < BOMBA_SAYISI; i++)
   {
     if(oyun->bombalar[i].aktif){
        // Kutuları her kenardan piksel daraltıyoruz (Hissiyatı iyileştirir)
        Rectangle DarSepet = { oyun->oyuncu.konum.x + 10, oyun->oyuncu.konum.y + 10,
                  oyun->oyuncu.konum.width - 10, oyun->oyuncu.konum.height - 10 };
        Rectangle DarBomba = { oyun->bombalar[i].konum.x + 20, oyun->bombalar[i].konum.y + 20,
                  oyun->bombalar[i].konum.width - 20, oyun->bombalar[i].konum.height - 20 };
      if(oyun->bombalar[i].aktif &&CheckCollisionRecs(DarSepet,DarBomba)){
         oyun->oyunDurumu = false;
         PlaySound(oyun->bombaSesi);
         return true;
        }
     }
    }
    
   return false;
         
   
}
void oyunuSifirla(Oyun* oyun){
   oyuncuBaslat(oyun);
   for(int i=0;i < MEYVE_SAYISI; i++){
      oyun->meyveler[i].aktif = false;
   }
   for(int i=0; i < BOMBA_SAYISI; i++){
    oyun->bombalar[i].aktif = false;
   }
   oyun->skor = 0;
   oyun->oyunDurumu=true;
}
void enYuksekSkoruKaydet(int skor) {
    FILE *dosya = fopen("enYuksekSkor.txt", "w");
    if (dosya != NULL) {
        fprintf(dosya, "%d", skor);
        fclose(dosya);
    }
}
// Dosyadaki en yüksek skoru okur
int enYuksekSkoruYukle() {
    int skor = 0;
    FILE *dosya = fopen("enYuksekSkor.txt", "r");
    if (dosya != NULL) {
        fscanf(dosya, "%d", &skor);
        fclose(dosya);
    }
    return skor;
}
void dosyayiKaydet(int sonSkor, int enYuksek) {
    // 1. Önce mevcut skorları "Ekleme" (Append) modunda listeye yazalım
    FILE *listeDosyasi = fopen("skor_gecmisi.txt", "a");
    if (listeDosyasi != NULL) {
        fprintf(listeDosyasi, "Skor: %d\n", sonSkor);
        fclose(listeDosyasi);
    }
    FILE *anaDosya = fopen("skorlarim.txt", "w");
    if (anaDosya != NULL) {
        fprintf(anaDosya, "============================\n");
        fprintf(anaDosya, "    EN YUKSEK SKOR: %d\n", enYuksek);
        fprintf(anaDosya, "============================\n\n");
        fprintf(anaDosya, "--- GECMIS SKORLAR ---\n");
        
        // Geçmiş skorları liste dosyasından okuyup buraya kopyalıyoruz
        FILE *gecmisOku = fopen("skor_gecmisi.txt", "r");
        if (gecmisOku != NULL) {
            char satir[50];
            while (fgets(satir, sizeof(satir), gecmisOku)) {
                fprintf(anaDosya, "%s", satir);
            }
            fclose(gecmisOku);
        }
        fclose(anaDosya);
    }
}



int main(int argc, char const *argv[]){
   //Başlatma işlemleri
   //Rectangle konum = {0, 500, 100, 10};
    Oyun oyun;
    oyun.oyunDurumu = true;
    

    InitWindow(GENISLIK, YUKSEKLIK, "Meyve yakalama oyunu");
    InitAudioDevice();
    oyun.arkaPlan = LoadTexture("resimcik/arkaplan.jpg");
    oyun.sepetResmi=LoadTexture("resimcik/sepet.png");
    oyun.bombaResmi=LoadTexture("resimcik/bomba.png");
    Texture2D meyveResimleri[FARKLI_MEYVE_TURU];
    meyveResimleri[0]=LoadTexture("resimcik/armut.png");
    meyveResimleri[1]=LoadTexture("resimcik/elma.png");
    meyveResimleri[2]=LoadTexture("resimcik/muz.png");
    meyveResimleri[3]=LoadTexture("resimcik/kiraz.png");
    meyveResimleri[4]=LoadTexture("resimcik/cilek.png");
    Music oyunMuzigi=LoadMusicStream("music/oyun.mp3");
    oyun.puanSesi=LoadSound("music/skor.mp3");
    oyun.bombaSesi=LoadSound("music/bomba.mp3");
    PlayMusicStream(oyunMuzigi);
    oyunuSifirla(&oyun);
    oyun.enYuksekSkor = enYuksekSkoruYukle();
    SetTargetFPS(60);
    while(!WindowShouldClose()){
      //Güncelleme işlemleri
      if(oyun.oyunDurumu){
         oyuncuGuncelle(&oyun);
         meyveOlustur(&oyun);
         meyveGuncelle(&oyun);
         meyvecarpismaAlgilama(&oyun);
         bombacarpismaAlgilama(&oyun);
         bombaOlustur(&oyun);
         bombaGuncelle(&oyun);
         UpdateMusicStream(oyunMuzigi);
        
      }
       
        
        
       //Çizim işlemleri
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawTexturePro(oyun.arkaPlan, 
                   (Rectangle){ 0, 0, (float)oyun.arkaPlan.width, (float)oyun.arkaPlan.height },
                   (Rectangle){ 0, 0, GENISLIK, YUKSEKLIK }, 
                   (Vector2){ 0, 0 }, 0.0f, WHITE);
        oyuncuCizdir(&oyun);
        meyveCizdir(&oyun,meyveResimleri);
        bombaCizdir(&oyun);
        puanYazdir(&oyun);

        if(!oyun.oyunDurumu){  

         static bool kaydedildi = false;
         if (!kaydedildi) {

             // Rekor kontrolü
             if (oyun.skor > oyun.enYuksekSkor) {
                 oyun.enYuksekSkor = oyun.skor;
                // Rekoru kalıcı olarak ayrı bir dosyada da tutmak her zaman daha güvenlidir
                 enYuksekSkoruKaydet(oyun.enYuksekSkor); 
             }
             dosyayiKaydet(oyun.skor,oyun.enYuksekSkor);
             kaydedildi = true;
            }
           if (IsKeyPressed(KEY_ENTER)) {
               oyunuSifirla(&oyun);
               kaydedildi=false;
            }
            //GÖRSELLEŞTİRME
            DrawRectangle(40, YUKSEKLIK/2-50,450, 220, BLACK);
            DrawText("GAME OWER!",130, YUKSEKLIK/2-40, 40, RED);
        
            //skoru yazdır
            DrawText(TextFormat("Skorun: %d", oyun.skor), 180, YUKSEKLIK/2 + 30, 25, WHITE);
            DrawText(TextFormat("En Yuksek: %d", oyun.enYuksekSkor), 150, YUKSEKLIK/2 + 65, 25, YELLOW);
            DrawText("Enter ->Yeniden Baslat",110,YUKSEKLIK/2+120,25,LIGHTGRAY);
        
        }
        
        EndDrawing();  
}
UnloadMusicStream(oyunMuzigi);
UnloadTexture(oyun.arkaPlan);
UnloadSound(oyun.puanSesi);
UnloadSound(oyun.bombaSesi);
for(int i=0 ;i<FARKLI_MEYVE_TURU; i++){
   UnloadTexture(meyveResimleri[i]);
}
UnloadTexture(oyun.bombaResmi);
UnloadTexture(oyun.sepetResmi);
CloseAudioDevice();
CloseWindow();
return 0;
}