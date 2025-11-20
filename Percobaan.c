/* PROGRAM BuatArsipBilanganBulat */
/* Contoh program yang menunjukkan cara menyimpan data ke dalam arsip beruntun.*/

#include <stdio.h>
#include <conio.h>

void bacaArsipBilangan();
void menyalinArsipBilangan();
void gabungData();
/* procedure and function prototypes declared here */

void main()
{
    /* DECLARATION: */
    FILE *Bil;  //arsip bilangan bulat
    int n;  //banyaknya bil bulat
    int i;  //pencacah pengulangan
    int x;  //peubah bil bulat dibaca dari keyboard

    /* ALGORITHM: */
   Bil = fopen("data.txt", "w");
    printf("jumlah bilangan = ");
    scanf("%d", &n);
    for (i = 1; i < n; i++)
    {
        printf("bilangan = ");
        scanf("%d\n", &x);
    }
    fclose(Bil);
}
//PPROGRAM BacaArsipTeksBilanganBulat
void bacaBilanganBulat()
{
    FILE *Bil;
    int x;

    //ALGORITHM
    Bil = fopen("data.txt", "r");
    fscanf(Bil, "%d", &x);
    while (!feof(Bil))
    {
        printf("%d\n", x);
        fscanf(Bil, "%d", &x);
    }
    fclose(Bil);
}
//


