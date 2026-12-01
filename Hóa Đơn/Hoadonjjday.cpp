#include<iostream>
#include<string>

using namespace std;
class NguoiBan{
    string HoTen;
    int ID;
    string DiaChi;
    int MaSoThue;
    int SDT;
    public:
    NguoiBan();
    void in();
    void nhap();
};
NguoiBan::NguoiBan(){
    HoTen = "";
    ID = 0;
    DiaChi = "";
    MaSoThue = 0;
    SDT = 0;
}
void NguoiBan::nhap(){
    cout << "Nhap Ten Nguoi Ban: "; getline(cin >> ws, HoTen);
    cout << "Nhap ID: "; cin >> ID;
    cout << "Nhap Dia Chi: "; getline(cin >> ws, DiaChi);
    cout << "Nhap Ma So Thue: "; cin >> MaSoThue;
    cout << "Nhap So Dien Thoai: "; cin >> SDT;
}
void NguoiBan::in(){
    cout << "Ten Nguoi Ban: " << HoTen <<endl;
    cout << "ID Nguoi Ban: " << ID <<endl;
    cout << "Nhap Dia Chi: " << DiaChi <<endl;
    cout << "Ma So Thue: " << MaSoThue <<endl;
     cout << "________________________________________\n";
}

class NguoiMua{
    string HoTen;
    int ID;
    string DiaChi;
    int SDT;

    public:
    NguoiMua();
    void in();
    void nhap();
};
NguoiMua::NguoiMua(){
    HoTen = "";
    ID = 0;
    DiaChi = "";
    SDT = 0;
}
void NguoiMua::nhap(){
    cout << "Nhap Ten Nguoi Mua: "; getline(cin >> ws, HoTen);;
    cout << "Nhap ID: "; cin >> ID;
    cout << "Nhap Dia Chi: "; getline(cin >> ws, DiaChi);
    cout << "Nhap So Dien Thoai: "; cin >> SDT;
}
void NguoiMua::in(){
    cout << "Ten Nguoi Ban: " << HoTen << endl;
    cout << "ID Nguoi Ban: " << ID << endl;
    cout << "Nhap Dia Chi: " << DiaChi << endl;
    cout << "So Dien Thoai: " << SDT << endl;
     cout << "________________________________________\n";
}

class MatHang{
    string TenHang;
    int SoLuong;
    double DonGia;
    string DonViTinh;

    public:
    friend class HoaDon;
    MatHang();
    double ThanhTien(){
        return SoLuong * DonGia;
    }
    void in();
    void nhap();
};

MatHang::MatHang(){
    TenHang = "";
    SoLuong = 0;
    DonGia = 0.0;
    DonViTinh = "";
}
void MatHang::nhap(){
    cout << "Nhap Ten Hang: "; getline(cin >> ws, TenHang); 
    cout << "Nhap So Luong: "; cin >> SoLuong;
    cout << "Nhap Don Gia: "; cin >> DonGia;
    cout << "Nhap Don Vi Tinh: "; getline(cin >> ws, DonViTinh);
}
void MatHang::in(){
    cout << "Ten hang: " << TenHang << "\n";
    cout << "So Luong: " << SoLuong << "\n";
    cout << "Don Gia: " << DonGia << "\n";
    cout << "Don Vi Tinh: " << DonViTinh << "\n";
     cout << "________________________________________\n";
}

class HoaDon{
    NguoiBan X;
    NguoiMua Y;
    int SoLoaiMatHang;
    MatHang *a;

    public:
    HoaDon();
    void in();
    void nhap();
    float TongTien(){
        float tong = 0;
        for(int i = 0; i< SoLoaiMatHang;i++){
            tong+= a[i].ThanhTien();
        }
        return tong;
    };
};

HoaDon::HoaDon(){
    //Nguoi ban va mua da khoi tao roi.
    SoLoaiMatHang = 0;
    a = NULL;
}
void HoaDon::nhap(){
    cout << "Nhap thong tin nguoi ban: \n";
    X.nhap();
    cout << "Nhap thong tin nguoi mua: \n";
    Y.nhap();
    cout << "Nhap so loai mat hang: \n";
    cin >> SoLoaiMatHang;
    a = new MatHang[SoLoaiMatHang];
    for(int i = 0; i<SoLoaiMatHang;i++){
        a[i].nhap();
    }
}
void HoaDon::in(){
    cout << "Thong tin nguoi ban: \n";
    X.in();
    cout << "Thong tin nguoi mua: \n";
    Y.in();
    cout << "Thong tin mat hang: \n";
    for(int i = 0; i<SoLoaiMatHang;i++){
        a[i].in();
    }
    cout << "Tong So Tien: " << TongTien() << '\n';
}


int main(){
    HoaDon ae;
    ae.nhap();
    ae.in();
    return 0;
}