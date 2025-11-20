/* PROGRAM CreateStudentFile */
/* An explanation of the program, which contains a brief description
of the problem that will be resolved, including the input and output.*/

/* DECLARATION: */
/* all names that are used globally declared here */
#include <stdio.h>
#include <conio.h>
#include <string.h>
#define NMAX 100
typedef struct{
    int id;
    char name [25];
    float grade;
}student;

typedef student studentTab [NMAX+1];
typedef char string [255];

/* procedure and function prototypes declared here */
// count the number of graduates
void countGraduates(FILE *stdFile, int * nOver2);

//print the graduates
void printGraduates();

//copy students data from file to array
void copyStudentFileToArray(string *namafile, studentTab students, int *n);

//print students data from file to array
void printStudentsArray(studentTab students, int n);

//export students to csv
void exportToCsv(string *namafile, studentTab students, int n);

//Copy the entire archive/file
void copyArchive(FILE *studentFile,
                    FILE *studentFile2);

//Menampilkan seluruh data
void menampilkanSeluruhSiswa(string *namafile, studentTab students, int n);

void loadData(string *namafile, studentTab students, int *jumlah);

void tampilkanData(studentTab, int jumlah);

void menghitungRataRata(studentTab, int jumlah);

void main()
{
    /* DECLARATION: */
    student aStudent;
    FILE *studentFile;
    int *numberOfGraduates;
    studentTab students;
    int n;
    string filename;
    string filename2;
    FILE *studentFile2;

    /* ALGORITHM: */

    studentFile = fopen("studentFile.dat", "wb");
    // printf("ID = "); scanf("%d", &aStudent.id);
    printf("(Input 9999 to stop) Input student ID = "); scanf("%d", &aStudent.id);
    while (aStudent.id != 9999){
        printf("Input Student Name = "); scanf("%s", &aStudent.name);
        printf("Input Student Grade = "); scanf("%f", &aStudent.grade);
        fwrite(&aStudent, sizeof(aStudent), 1, studentFile);
        printf("(Input 9999 to stop) Input student ID = ");
        scanf("%d", &aStudent.id);
    }

    fclose(studentFile);

    strcpy(filename, "studentFile.dat");
    countGraduates(studentFile, &numberOfGraduates);
    printf("\n Number of graduates is %d", numberOfGraduates);
    printf("\nThe Graduates : \n");
    printGraduates();

    //copy file dat ke array
    copyStudentFileToArray(filename, students, &n);
    printf("\nStudent list : \n");
    printStudentsArray(students, n);

    //copy to  CSV
    strcpy(filename, "studentFile.csv");
    exportToCsv(filename, students, n);

    //
    copyArchive(studentFile, studentFile2);
    printf("\nFile copied succesfully\n");

    //algoritme mencetak isi studentFile2.dat
    strcpy(filename2, "studentFile2.dat");
    copyStudentFileToArray(filename2, students, &n);
    printf("\nStudent list from studentFile2: \n");
    printStudentsArray(students, n);

    printf("\n>>> Data berhasil disimpan <<<\n");

    printf("\n--- Rata-rata Nilai Mahasiswa ---\n");
    menghitungRataRata(students, n);

    return;
}

// Count the number of the graduates
void countGraduates(FILE *stdFile, int * nOver2){
    // DECLARATION
    FILE *studentFile;
    student studentRec;

    // ALGORITHM
    studentFile = fopen("nama", "rb");
    while(fread(&studentRec, sizeof(studentRec), 1, studentFile) == 1){
        if(studentRec.grade > 88){
           printf("ID: %d\n", studentRec.id);
            printf("Name: %s\n", studentRec.name);
            printf("Grade: %.2f\n", studentRec.grade);
        }
    }
    fclose(studentFile);
}

void printGraduates()
{
    // DECLARATION
    FILE *stdFile;
    student studentRec;

    // ALGORITHM
    stdFile = fopen("studentFile.dat", "rb");
    while (fread(&studentRec, sizeof(studentRec), 1, stdFile) == 1){
        printf("ID: %d\n", studentRec.id);
        printf("Name: %s\n", studentRec.name);
        printf("Grade: %.2f\n", studentRec.grade);
    }
    fclose(stdFile);
}

void copyStudentFileToArray(string *namafile, studentTab students, int *n){
    // DECLARATION
    FILE *studentFile;
    student studentRec;
    int i;  //index array

    // ALGORITHM
    studentFile = fopen(*namafile,"rb");
    i = 0;
    while (fread(&studentRec, sizeof(studentRec), 1, studentFile) == 1)
    {
        i = i + 1;
        students[i] = studentRec;
    }
    fclose(studentFile);
    *n = i;
}

//print student to array
void printStudentsArray(studentTab students, int n){
    //DECLARATION
    int i; //index array

    //ALGORITHM
    for (i = 1; i <= n; i++){
        printf("\nStudent-%d: \n", i);
        printf("\nID: %d", students[i].id);
        printf("\nName: %s", students[i].name);
        printf("\nGrade: %.2f", students[i].grade);
    }
}

void exportToCsv(string *filename, studentTab students, int n){
    //DECLARATION
    int i; //counter

    //ALGORITHM
    FILE *file = fopen(filename, "w");
    if (file == NULL){
        printf("Could be open file for writing.\n");
        return;
    }
    fprintf(file, "sep=,\n");    //making sure separator is comma
    fprintf(file, "ID, Name, Grade\n");
    for (i = 0; i < n; i++)
    {
        fprintf(file, "%d,%s,%.2f\n", students[i].id, students[i].name, students[i].grade);
    }
    fclose(file);
    printf("\nData written successfully save to %s\n", filename);
}

void copyArchive(FILE *studentFile,
                    FILE *studentFile2){
    //DECLARATION
    student studentRec;

    //ALGORITHM
    studentFile = fopen("studentFile.dat", "rb");
    studentFile2 = fopen("studentFile2.dat", "wb");
    while (fread(&studentRec, sizeof (studentRec), 1, studentFile) == 1){
        fwrite(&studentRec, sizeof(studentRec), 1, studentFile2);
        }
    fclose(studentFile);
    fclose(studentFile2);
}

void menampilkanSeluruhSiswa(string *namafile, studentTab students, int n)
{
    //DECLARATION
    FILE *studentFile;
    studentFile = fopen("studentFile.dat", "rb");

    //ALGORITHM
    if (n == 0)
    {
        printf("Array kosong/ tidak ada data.\n ");
        return;
    }
    printf("\n======= LIHAT DATA MAHASISWA  ======\n");
    for (int i = 1; i < n; i++)
    {
        printf("\nID    : %d\n", students[i].id);
        printf("\nName  : %s\n", students[i].name);
        printf("\nNilai : %.2f\n", students[i].grade);
    }
    fclose(studentFile);
}
void menghitungRataRata(studentTab students, int jumlah)
{
    if (jumlah == 0) {
        printf("Tidak ada data untuk dihitung.\n");
        return;
    }

    float total = 0;

    // Jika kamu pakai index mulai dari 1:
    for (int i = 1; i <= jumlah; i++) {
        total += students[i].grade;
    }

    float rata = total / jumlah;
    printf("Rata-rata nilai mahasiswa: %.2f\n", rata);
}


