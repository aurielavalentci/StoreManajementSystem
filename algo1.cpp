#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstring>

using namespace std;

struct karyawan{
    int id;
    char nama[50];
};
struct barang{
    char nama[50];
    int harga;
    int stok;
};
void loginAdmin(){
    string username;
    int password;
    bool berhasil = false;
    while(!berhasil){
        cout<<"-----------------------------------------\n";
        cout<<"               LOGIN ADMIN\n";
        cout<<"-----------------------------------------\n";
        cout<<endl;
        cout<<"Masukkan Username : ";
        cin>>username;
        if(username != "cocoaadm"){
            cout<<"Username anda salah, Ulangi!\n";
            continue; 
        }
        cout<<"Masukkan Password : ";
        cin>>password;
        if(password != 12345){
            cout<<"Password anda salah, Ulangi!\n";
            continue; 
        }
        cout<<endl;
        cout<<"          Login anda berhasil!\n";
        berhasil = true;
    }
}
int inputAngka(){
    int x;
    while(!(cin>>x)){
        cout<<"Input harus angka : ";
        cin.clear();
        cin.ignore(1000,'\n');
    }
    return x;
}
void bubbleSort(barang *b, int n){
    for(int i=0;i<n-1;i++){
        for(int j=0;j<n-i-1;j++){
            if(b[j].harga > b[j+1].harga){
                barang temp = b[j];
                b[j] = b[j+1];
                b[j+1] = temp;
            }
        }
    }
}
int partition(barang *b, int low, int high){
    int pivot = b[high].harga;
    int i = low - 1;
    for(int j=low; j<high; j++){

        if(b[j].harga > pivot){

            i++;

            barang temp = b[i];
            b[i] = b[j];
            b[j] = temp;
        }
    }
    barang temp = b[i+1];
    b[i+1] = b[high];
    b[high] = temp;
    return i+1;
}
void quickSort(barang *b, int low, int high){
    if(low < high){
        int pi = partition(b, low, high);
        quickSort(b, low, pi-1);
        quickSort(b, pi+1, high);
    }
}
int seqSearch(barang *b, int n, char nama[]){
    for(int i=0;i<n;i++){
        if(strcmp(b[i].nama,nama)==0){
            return i;
        }
    }
    return -1;
}
void sortNama(barang *b, int n){
    for(int i=0;i<n-1;i++){
        for(int j=0;j<n-i-1;j++){
            if(strcmp(b[j].nama,b[j+1].nama) > 0){
                barang temp = b[j];
                b[j] = b[j+1];
                b[j+1] = temp;
            }
        }
    }
}
int binarySearch(barang *b, int n, char nama[]){
    int kiri=0;
    int kanan=n-1;
    while(kiri<=kanan){
        int mid=(kiri+kanan)/2;
        int hasil = strcmp(b[mid].nama,nama);
        if(hasil==0)
            return mid;
        else if(hasil<0)
            kiri=mid+1;
        else
            kanan=mid-1;
    }
    return -1;
}
void tambahKaryawan(){
    int jumlah;
    cout<<"=========================================\n";
    cout<<"             TAMBAH KARYAWAN\n";
    cout<<"=========================================\n";
    cout<<endl;
    cout<<"Masukkan Jumlah karyawan : ";
    jumlah = inputAngka();
    if(jumlah<=0){
        cout<<"       Jumlah tidak valid\n";
        cout<<"-----------------------------------------\n";
        return;
    }
    karyawan *k = new karyawan[jumlah];
    FILE *file = fopen("karyawan.txt","a");
    if(file==NULL){
        cout<<"          File tidak bisa dibuka\n";
        cout<<"-----------------------------------------\n";
        return;
    }
    for(int i=0;i<jumlah;i++){
        cout<<"Masukkan ID Karyawan : ";
        k[i].id = inputAngka();
        cout<<"masukkan Nama Karyawan : ";
        cin>>k[i].nama;
        fprintf(file,"%d %s\n",k[i].id,k[i].nama);
    }
    fclose(file);
    delete[] k;
    cout<<"\n       Data anda sudah tersimpan\n";
    cout<<"-----------------------------------------\n";
}
void lihatKaryawan(){
    FILE *file = fopen("karyawan.txt","r");
    if(file==NULL){
        cout<<"             belum ada data \n";
        cout<<"-----------------------------------------\n";
        return;
    }
    karyawan k;
    cout<<"=========================================\n";
    cout<<"             DATA KARYAWAN\n";
    cout<<"=========================================\n";
    cout<<left<<setw(12)<<"ID"<<setw(22)<<"Nama"<<endl;
    cout<<"=========================================\n";
    while(fscanf(file,"%d %s",&k.id,k.nama)!=EOF){
        cout<<left<<setw(12)<<k.id
            <<setw(22)<<k.nama<<endl;
    }
    cout<<"=========================================\n";
    fclose(file);
}
void cariKaryawan(){
    int id;
    cout<<"=========================================\n";
    cout<<"             CARI KARYAWAN\n";
    cout<<"=========================================\n";
    cout<<endl;
    cout<<"Masukkan ID karyawan : ";
    id = inputAngka();
    FILE *file = fopen("karyawan.txt","r");
    if(file==NULL){
        cout<<"            File kosong\n";
        cout<<"-----------------------------------------\n";
        return;
    }
    karyawan k;
    bool ketemu=false;
    while(fscanf(file,"%d %s",&k.id,k.nama)!=EOF){
        if(k.id==id){
            cout<<"           Data ditemukan\n"<<endl;
            cout<<"-----------------------------------------\n";
            cout<<"  ID Karyawan : "<<k.id<<endl;
            cout<<"  Nama Karyawan : "<<k.nama<<endl;
            cout<<"-----------------------------------------\n";
            ketemu=true;
        }
    }
    if(!ketemu)
        cout<<"        Data tidak ditemukan\n";
        cout<<"-----------------------------------------\n";
    fclose(file);
}
int hitungBarang(){
    FILE *file = fopen("barang.txt","r");
    if(file==NULL)
        return 0;
    int jumlah=0;
    barang b;
    while(fscanf(file,"%s %d %d",b.nama,&b.harga,&b.stok)!=EOF){
        jumlah++;
    }
    fclose(file);
    return jumlah;
}
void tambahBarang(){
    int jumlah;
    cout<<"=========================================\n";
    cout<<"             TAMBAH BARANG\n";
    cout<<"=========================================\n";
    cout<<endl;
    cout<<"Masukkan Jumlah barang : ";
    jumlah = inputAngka();
    if(jumlah<=0){
        cout<<"Jumlah tidak valid\n";
        return;
    }
    barang *b = new barang[jumlah];
    FILE *file = fopen("barang.txt","a");
    for(int i=0;i<jumlah;i++){
        cout<<"Masukkan Nama barang : ";
        cin>>b[i].nama;
        cin.ignore();
        cout<<"Masukkan Harga Barang : ";
        b[i].harga = inputAngka();
        cout<<"Masukkan Stok Barang : ";
        b[i].stok = inputAngka();
        fprintf(file,"%s %d %d\n",b[i].nama,b[i].harga,b[i].stok);
    }
    fclose(file);
    delete[] b;
    cout<<"     Data barang berhasil ditambahkan\n";
    cout<<"-----------------------------------------\n";
}
void lihatBarang(){
    int n = hitungBarang();
    int jumlah = 0;
    if(n==0){
        cout<<"Data barang masih kosong\n";
        return;
    }

    barang *b = new barang[n];
    FILE *file = fopen("barang.txt","r");
    if(file == NULL){
       return;
     }
    while(fscanf(file,"%s %d %d",b->nama,&b->harga,&b->stok)!=EOF){
         jumlah++;
      }
    fclose(file);
    int metode;
    cout<<"-----------------------------------------\n";
    cout<<"             Pilih Metode\n";
    cout<<"-----------------------------------------\n";
    cout<<"1. Ascending (Bubble Sort)\n";
    cout<<"2. Descending (Quick Sort)\n";
    cout<<"Pilih : ";
    cout<<endl;
    metode = inputAngka();
    if(metode==1)
        bubbleSort(b,n);
    else
        quickSort(b,0,n-1);
    cout<<"===================================================\n";
    cout<<"                   DATA BARANG\n";
    cout<<"\n=================================================\n";
    cout<<left
        <<setw(20)<<"Nama Barang"
        <<setw(15)<<"Harga"
        <<setw(10)<<"Stok"<<endl;
    cout<<"=================================================\n";
    for(int i=0;i<n;i++){
         cout<<left
             <<setw(20)<<b[i].nama
             <<setw(15)<<b[i].harga
             <<setw(10)<<b[i].stok
             <<endl;
         }
    cout<<"=================================================\n";
    delete[] b;
}
void editBarang(){
    int n = hitungBarang();
    if(n == 0){
        cout<<"-----------------------------------------\n";
        cout<<"           Data barang kosong\n";
        cout<<"-----------------------------------------\n";
        return;
    }
    barang *b = new barang[n];
    FILE *file = fopen("barang.txt","r");
    for(int i=0;i<n;i++){
        fscanf(file,"%s %d %d",b[i].nama,&b[i].harga,&b[i].stok);
    }
    fclose(file);
    char cari[50];
    cout<<"=========================================\n";
    cout<<"             EDIT BARANG\n";
    cout<<"=========================================\n";
    cout<<"Masukkan nama barang yang ingin diedit : ";
    cin>>cari;
    int index = seqSearch(b,n,cari);
    if(index == -1){
        cout<<"        Barang tidak ditemukan\n";
        cout<<"-----------------------------------------\n";
        return;
    }
    cout<<"\n            DATA LAMA\n";
    cout<<"-----------------------------------------\n";
    cout<<"Nama  : "<<b[index].nama<<endl;
    cout<<"Harga : "<<b[index].harga<<endl;
    cout<<"Stok  : "<<b[index].stok<<endl;
    cout<<"-----------------------------------------\n";
    cout<<"\n        Masukkan Data Baru\n";
    cout<<"Nama Barang baru : ";
    cin>>b[index].nama;
    cout<<"Harga Barang baru : ";
    b[index].harga = inputAngka();
    cout<<"Stok Barang baru : ";
    b[index].stok = inputAngka();
    file = fopen("barang.txt","w");
    for(int i=0;i<n;i++){
        fprintf(file,"%s %d %d\n",b[i].nama,b[i].harga,b[i].stok);
    }
    fclose(file);
    delete[] b;
    cout<<"-----------------------------------------\n";
    cout<<"     Data berhasil diupdate\n";
    cout<<"-----------------------------------------\n";
}
void cariBarang(){
    int n = hitungBarang();
    if(n==0){
        cout<<"             Data kosong\n";
        cout<<"-----------------------------------------\n";
        return;
    }
    barang *b = new barang[n];
    FILE *file = fopen("barang.txt","r");
    for(int i=0;i<n;i++){
        fscanf(file,"%s %d %d",b[i].nama,&b[i].harga,&b[i].stok);
    }
    fclose(file);
    int metode;
    cout<<"=========================================\n";
    cout<<"             CARI BARANG\n";
    cout<<"=========================================\n";
    cout<<"Pilih Metode :\n";
    cout<<"1 Sequential Search\n";
    cout<<"2 Binary Search\n";
    cout<<"Pilih : ";
    metode = inputAngka();
    char nama[50];
    cout<<"-----------------------------------------\n";
    cout<<endl;
    cout<<"Masukkan Nama barang : ";
    cout<<"-----------------------------------------\n";
    cin>>nama;
    int index;
    if(metode==1)
        index = seqSearch(b,n,nama);
    else{
        sortNama(b,n);
        index = binarySearch(b,n,nama);
     }
    if(index==-1){
        cout<<"       Barang tidak ditemukan\n";
        cout<<"-----------------------------------------\n";
    }else{
        cout<<"           Barang ditemukan\n";
        cout<<"-----------------------------------------\n";
        cout<<"   Nama Barang : "<<b[index].nama<<endl;
        cout<<"   Harga Barang : "<<b[index].harga<<endl;
        cout<<"   Stok Barang : "<<b[index].stok<<endl;
        cout<<"-----------------------------------------\n";
    }
    delete[] b;
}
void menuAdmin(){
    int pilih;
    do{
        cout<<"=========================================\n";
        cout<<"               MENU ADMIN\n";
        cout<<"=========================================\n";
        cout<<" 1. Tambah Karyawan\n";
        cout<<" 2. Lihat Karyawan\n";
        cout<<" 3. Cari Karyawan\n";
        cout<<" 4. Logout\n";
        cout<<"-----------------------------------------\n";
        cout<<"Pilih : ";
        pilih = inputAngka();

        if(pilih==1) tambahKaryawan();
        else if(pilih==2) lihatKaryawan();
        else if(pilih==3) cariKaryawan();
        else if(pilih==4){
            cout<<"Logout...\n";
        }else{
            cout<<"Menu tidak tersedia\n";
		}
    }while(pilih!=4);
}
void menuKaryawan(){
    int pilih;
    do{
        cout<<"=========================================\n";
        cout<<"               MENU ADMIN\n";
        cout<<"=========================================\n";
        cout<<" 1. Tambah Barang\n";
        cout<<" 2. Lihat Barang\n";
        cout<<" 3. Edit Barang\n";
        cout<<" 4. Cari Barang\n";
        cout<<" 5. Logout\n";
        cout<<"-----------------------------------------\n";
        cout<<"Pilih : ";
        pilih = inputAngka();
        if(pilih==1) 
            tambahBarang();
        else if(pilih==2) 
            lihatBarang();
        else if(pilih==3) 
            editBarang();
        else if(pilih==4) 
            cariBarang();
        else if(pilih==5)
            cout<<"Logout...\n";
        else
            cout<<"Menu tidak tersedia\n";
    }while(pilih!=5);
}
int main(){
    int pilih;
    do{
        cout<<"=========================================\n";
        cout<<"        SISTEM MANAJEMEN TOKO\n";
        cout<<"            COCOA HEAVEN\n";
        cout<<"=========================================\n";
        cout<<endl;
        cout<<"\n  MENU UTAMA\n";
        cout<<"-----------------------------------------\n";
        cout<<"     1. Login Admin\n";
        cout<<"     2. Karyawan\n";
        cout<<"     3. Keluar\n";
        cout<<"-----------------------------------------\n";
        cout<<"Pilih : ";
        pilih = inputAngka();
        if(pilih==1){
			loginAdmin();
            menuAdmin();
            system("cls"); 
        }
        else if(pilih==2){
            menuKaryawan();
            system("cls"); 
        }
        else if(pilih==3){
            cout<<"Program selesai...\n";
        }else{
            cout<<"Menu tidak tersedia\n";
		}
    }while(pilih!=3);
}
