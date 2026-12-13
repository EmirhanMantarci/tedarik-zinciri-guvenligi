#include <stdio.h>      //printf kütüphanesi
#include "cJSON.h"      //json dosyalarýný okuyo

int main() {
    
    const char *metin = "{\"ad\":\"Emirhan\",\"yas\":19}"; //bilgi içeren bir yazi

 
    cJSON *json = cJSON_Parse(metin); //yazýyý kütüphaneye gönderdik


    cJSON *ad = cJSON_GetObjectItem(json, "ad"); //ad bilgisini çektik


    printf("Ad: %s\n", ad->valuestring);

 
    cJSON_Delete(json); //hafýzayý temizledik

    return 0;
}
