/* PROGRAM CreateSudentFile */
/* An explanation of the program, which contains a brief description
of the problem that will be resolved, including the input and output.*/

/* DECLARATION: */
#include <stdio.h>
#include <stdio.h>
#include <conio.h>
#include <string.h>
#define NMAX 100
typedef struct
{
    int id;
    char name[25];
    float grade;
}Student;

typedef Student StudentTab[NMAX+1];
typedef char string[255];
/* procedure and function prototypes declared here */
//count the number of graduates
void countGraduates(FILE *stdFile, int *nOver2);

//print the graduates
void printGraduates();

//copy students data from file to array
void copyStudentFileToArray(string namafile, StudentTab students, int *n);

//print students array
void printStudentsArray(StudentTab students, int n);

//export students to csv
void exportToCsv(string *namafile, StudentTab students, int n);

//Copy the entire archive/file
void copyArchive(FILE *studentFile,
                    FILE *studentFile2);


void main()
{
    /* DECLARATION: */
    Student aStudent;
    FILE *studentFile;
    int numberOfGraduates;
    int n;
    string filename;

    /* ALGORITHM: */
    studentFile = fopen("students.txt", "wb");
    printf("ID = "); scanf("%d", &aStudent.id);
    while (aStudent.id != 9999){
        printf("Input Student Name = "); scanf("%s", &aStudent.name);
        printf("Input Student Grade = "); scanf("%f", &aStudent.grade);
        fwrite(&aStudent, sizeof(aStudent), 1, studentFile);
        printf("(Input 9999 to stop) Input student ID = "); scanf("%d", &aStudent.id);
    }
    fclose(studentFile);

    strcpy(filename, "studentFile.dat");
    countGraduates(studentFile, &numberOfGraduates);
    printf("\nNumber od graduates is %d", numberOfGraduates);
    printf("\nThe Graduates : \n");
    printGraduates();
    copyStudentFileToArray(filename, Student, &n);
    printf("\nStudent List : \n");
    printStudentsArray(Student, n);
    strcpy(filename, "studentFile.csv");
    exportToCsv(filename, Student, n);

    getch();
}
//count the number of graduates
void countGraduates(FILE *stdFile, int *nOver2)
{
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

//Print the graduates
void printGraduates()
{
    // DECLARATION
    FILE *stdFile;
    Student studentRec;

    // ALGORITHM
    stdFile = fopen("studentFile.dat", "rb");
    while (fread(&studentRec, sizeof(studentRec), 1, stdFile) == 1){
        printf("ID: %d\n", studentRec.id);
        printf("Name: %s\n", studentRec.name);
        printf("Grade: %.2f\n", studentRec.grade);
    }
    fclose(stdFile);
}

//copy students data from file to array
void copyStudentFileToArray(string namafile, StudentTab students, int *n)
{
    //DECLARATION
    FILE *studentFile;
    Student studentRec;
    int i; //index array

    //ALGORITHM
    studentFile = fopen(namafile, "rb");
    i = 0;
    while (fread(&studentRec, sizeof(studentRec), 1, studentFile) == 1){
    i = i + 1;
    students[i] = studentRec;
    }
    fclose(studentFile);
    *n = i;
}

//print students array
void printStudentsArray(StudentTab students, int n)
{
    //DECLARATION
    int i; //index array

    //ALGORITHM
    for (i =1; i <= n; i++)
    {
        printf("Student-%d: \n", i);
        printf("\tID: %d\n", students[i].id);
        printf("\tName: %s\n", students[i].name);
        printf("\tGrade: %.2f\n", students[i].grade);
    }
}

//export students to csv
void exportToCsv(string *namafile, StudentTab students, int n)
{
    //DECLARATION
    int i; //counter

    //ALGORITHM
    FILE *studentFile = fopen(namafile, "w");
    if (file == NULL)
    {
        printf("Could not open file for writing.\n");
        return;
    }
    fprintf(file,"sep=,\n");    //making sure separator is comma
    fprintf(file, "ID,Name,Grade\n");
    for (i =1; i <= n; i++)
    {
        fprintf(file, "%d,%s,%.2f\n", Students[i].id, Students[i].name, Students[i].name, Students[i].grade);
    }
    fclose(studentFile);
    printf("\nData succesfully saved to %s\n", filename);
}

void copyStudentFiletoArray(string namafile, StudentTab students, int *n) {
    FILE *stdFile;
    StudentTab studentRec;
    int i = 0;

    stdFile = fopen(namafile, "rb");
    if (stdFile == NULL) {
        printf("Gagal membuka file!\n");
        *n = 0;
        return;
    }

    while (fread(&studentRec, sizeof(StudentData), 1, stdFile) == 1) {
        if (i >= max_students) {
            printf("PERINGATAN: Data lebih dari kapasitas array!\n");
            break;
        }
        i++;
        students[i] = studentRec;
    }

    fclose(stdFile);
    *n = i; // jumlah record terbaca
}

void printStudentArray(studentTab students, int n) {
    if (n == 0) {
        printf("Array kosong / tidak ada data.\n");
        return;
    }

    printf("\n=== DATA DALAM ARRAY ===\n");

    for (int i = 1; i <= n; i++) {
        printf("Record-%d\n", i);
        printf("\tID    : %d\n", students[i].id);
        printf("\tNama  : %s\n", students[i].name);
        printf("\tNilai : %.2f\n\n", students[i].grade);
    }
}

