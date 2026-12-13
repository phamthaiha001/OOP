#include<iostream>
#include<string>
#include<iomanip>
#include<ctime>
#include<cstdlib>
#include<cctype> //<-để dùng std::toupper, trả về kiểu viết hoa, không có trả về bình thường
//Bool default = false
// if (default) => ko lam gi ca tai if() o day check xem bool = true hay ko

//Bai nay su dung mang con tro, vay nen '.' chuyen thanh '->'
//Gio thi su dung thua ke r nen co vai lop con nua.
//Chuyen PhuongTien -> Lop Co So Truu Tuong, ko viet duoc "PhuongTien PT" nua.
class PhuongTien{
    protected:
    int MaXe;
    //std::string LoaiXe; Bo cai nay bo di tai gio minh dung ham ao de thay the.
    int GioVao;
    int ThoiGianDo;

    //2 ham dung ho tro dung chung cho cac lop con:
    double TinhPhiTheoGio(double gia) const; //<- Khac nhau o cac don gia co ban, do TinhPhi() -> virtual r nen gio dung ham nay de tinh
    //cai nay tuong tu nhu vay
    void HienThiChiPhi() const;

    
    public:
    PhuongTien();
    PhuongTien(int Ma, int Gio, int ThoiGian);

    //getter, setters:
    int LayMaXe() const;
    int LayGioVao() const;
    int LayThoiGianDo() const;
    void DatMaXe(int Ma);
    void DatGioVao(int GioVao);
    void DatThoiGianDo(int HOURS);

    //Destructor ao (virtual). Khi delete mot PhuongTien thi destructor cac lop con (Car/Motor/Bike) duoc goi truoc,
    //roi moi den ~PhuongTien() => It ro ri bo nho hon. Dunno how that works bro v:
    virtual ~PhuongTien();

    //Cac ham ao:
    virtual std::string LayLoaiXe() const = 0; //<- Tra ve thuoc tinh xe (Car/Motor/Bike/...)
    virtual double TinhPhi() const = 0;
    virtual void HienThi() const = 0;
    //Ham sao chep:
    virtual PhuongTien* Copy() const = 0;
};

PhuongTien::PhuongTien(){
    MaXe = 0;
    //LoaiXe = "";
    GioVao = 0;
    ThoiGianDo = 0;
}
PhuongTien::PhuongTien(int Ma, int Gio, int ThoiGian){
    MaXe = Ma;
    //LoaiXe = Loai;
    GioVao = Gio;
    ThoiGianDo = ThoiGian; 
}
void PhuongTien::DatMaXe(int MaXe){
    this->MaXe = MaXe;
}
void PhuongTien::DatThoiGianDo(int ThoiGianDo){
    if(ThoiGianDo>=1 && ThoiGianDo<=23){
        this->ThoiGianDo = ThoiGianDo;
    }
}
void PhuongTien::DatGioVao(int GioVao){
    if(GioVao>=1 && GioVao <=23){
        this->GioVao = GioVao;
    }
}
int PhuongTien::LayMaXe() const{
    return MaXe;
}
int PhuongTien::LayGioVao() const{
    return GioVao;
}
int PhuongTien::LayThoiGianDo() const{
    return ThoiGianDo;
}

double PhuongTien::TinhPhiTheoGio(double gia) const{
    bool GioCaoDiem = (GioVao>=6 && GioVao<=10) || (GioVao>=15 && GioVao<=19); //<- GioCaoDiem = true neu thoa man 1 trong 2
    double tong;

    for(int i = 0; i<ThoiGianDo; i++){
        if(i<2){
            if(GioCaoDiem){
                tong+= gia*1.30;
            }
            else{
                tong+= gia*0.95;
            }
        }
        else{
            tong+= gia*0.9;
        }
    }
    return tong;
}
void PhuongTien::HienThiChiPhi() const{
    std::cout << "Phi Do Xe: $" << std::fixed << std::setprecision(2) << TinhPhi() << '\n';
}
void PhuongTien::HienThi() const{
    std::cout << "ID: " << MaXe << "||Loai xe: " << LayMaXe() << "||Gio vao: " <<GioVao <<"h"
              << "||Thoi gian do: " << ThoiGianDo << "h" << '\n';
              //Bo phan phi do xe sang ham rieng de dung cho cac lop con
}

class Car final: public PhuongTien{
    private:
    int NumberOfSeats;

    public:
    Car(int MaXe, int GioVao, int ThoiGianDo, int NumberOfSeats);
    int SoChoNgoi() const; //setter cho NumberofSeats;

    std::string LayLoaiXe() const override;
    double TinhPhi() const override;
    void HienThi() const override;

    PhuongTien* Copy() const override;
};
Car::Car(int MaXe, int GioVao, int ThoiGianDo, int NumberOfSeats) : PhuongTien(MaXe, GioVao, ThoiGianDo){
    this->NumberOfSeats = NumberOfSeats;
}
int Car::SoChoNgoi() const{
    return NumberOfSeats;
}
std::string Car::LayLoaiXe() const{
    return "Car";
}
double Car::TinhPhi() const{
    return TinhPhiTheoGio(6.0);
}
void Car::HienThi() const{
    PhuongTien::HienThi();
    std::cout << "||So cho ngoi: " << NumberOfSeats << '\n';
    HienThiChiPhi();
}
PhuongTien* Car::Copy() const{
    return new Car(*this);
}

class Motorbike final: public PhuongTien{
    private:
    int engineCapacity;

    public:
    Motorbike(int MaXe, int GioVao, int ThoiGianDo, int engineCapacity);
    int DungTich() const; //setter cho NumberofSeats;

    std::string LayLoaiXe() const override;
    double TinhPhi() const override;
    void HienThi() const override;

    PhuongTien* Copy() const override;
};
Motorbike::Motorbike(int MaXe, int GioVao, int ThoiGianDo, int engineCapacity) : PhuongTien(MaXe, GioVao, ThoiGianDo){
    this->engineCapacity = engineCapacity;
}
int Motorbike::DungTich() const{
    return engineCapacity;
}
std::string Motorbike::LayLoaiXe() const{
    return "Motorbike";
}
double Motorbike::TinhPhi() const{
    return TinhPhiTheoGio(4.0);
}
void Motorbike::HienThi() const{
    PhuongTien::HienThi();
    std::cout << "Dung Tich: " << engineCapacity << "cc" << '\n';
    HienThiChiPhi();
}
PhuongTien* Motorbike::Copy() const{
    return new Motorbike(*this);
}

class Bicycle final: public PhuongTien{
    private:
    bool isElectric;

    public:
    Bicycle(int MaXe, int GioVao, int ThoiGianDo, bool isElectric);
    bool XeDien() const; //setter cho NumberofSeats;

    std::string LayLoaiXe() const override;
    double TinhPhi() const override;
    void HienThi() const override;

    PhuongTien* Copy() const override;
};
Bicycle::Bicycle(int MaXe, int GioVao, int ThoiGianDo, bool isElectric) : PhuongTien(MaXe, GioVao, ThoiGianDo){
    this->isElectric = isElectric;
}
bool Bicycle::XeDien() const{
    return isElectric;
}
std::string Bicycle::LayLoaiXe() const{
    return "Bicycle";
}
double Bicycle::TinhPhi() const{
    return TinhPhiTheoGio(2.0);
}
void Bicycle::HienThi() const{
    PhuongTien::HienThi();
    std::cout << "||Loai xe dap: " << (isElectric ? "Xe dap dien" : "Xe dap thuong") << '\n';
    HienThiChiPhi();
}
PhuongTien* Bicycle::Copy() const{
    return new Bicycle(*this);
}

class BaiDoXe{
    private:
    int ID_BaiDoXe;
    char KichCo;
    int SoLuong_PT;
    int Capacity;
    PhuongTien** PT;
    //static const int PT_ToiDa = 3;
    //PhuongTien PT[PT_ToiDa];

    public:
    BaiDoXe();
    BaiDoXe(int ID, char size);
    //Rule of three
    ~BaiDoXe();
    BaiDoXe(const BaiDoXe& park); //park = copy, deep copy khi khoi tao doi tuong moi tu doi tuong cu
    BaiDoXe& operator=(const BaiDoXe& park); //deep copy khi gan hai doi tuong cho nhau

    //______________________________________________________________________________________________________
    int LayMa() const;
    bool DaDay() const;
    bool ThemXe(PhuongTien* v);
    bool XoaXe(int MaXe);
    int Index_PT(int MaXe)const;
    void HienThi() const;
    void resize(int NewCapacity);//Chinh lai kick co bai do xe
    //______________________________________________________________________________________________________
    bool CoLoai(std::string Loai, int& dem, double& tong) const; //<- dung de hien thi loai xe minh can
};

BaiDoXe::BaiDoXe(){
    ID_BaiDoXe = 0;
    KichCo = 's';
    SoLuong_PT = 0;
    Capacity = 1;
    PT = new PhuongTien*[Capacity];
    for(int i = 0; i<Capacity;i++){
        PT[i] = nullptr;
    }
}
BaiDoXe::BaiDoXe(int ID, char size){
    ID_BaiDoXe = ID;
    KichCo = size;
    SoLuong_PT = 0;
    Capacity = (KichCo=='S')? 1 : (KichCo=='M')? 2 : 3;
    PT = new PhuongTien*[Capacity]; //Do la mang con tro nen dung new
    for(int i = 0; i<Capacity;i++){
        PT[i] = nullptr; //Moi vung nho chua hop le gan nullptr
    }
}
BaiDoXe::~BaiDoXe(){
    if(PT!=nullptr){
        for(int i = 0; i<Capacity;i++){
            delete PT[i]; // Nhờ destructor ảo: ~Car()/~Motorcycle()/~Bicycle() chạy trước rồi tới ~PhuongTien()
            PT[i] = nullptr;
        }
        delete[] PT;
        PT = nullptr; 
    }
}
BaiDoXe::BaiDoXe(const BaiDoXe& park){ //gan toan bo du lieu cua bai do xe cu -> moi
    ID_BaiDoXe = park.ID_BaiDoXe;
    KichCo = park.KichCo;
    SoLuong_PT = park.SoLuong_PT;
    Capacity = park.Capacity;
    PT = new PhuongTien*[Capacity]; 
    for(int i = 0; i<Capacity;i++){ //copy lai du lieu neu ma ko rong
        if(i < SoLuong_PT && park.PT[i] != nullptr){
            //PT[i] = new PhuongTien(*(park.PT[i])); -> không biên dịch được với lớp trừu tượng; 
            PT[i] = park.PT[i]->Copy(); //Copy() (ảo) tự tạo đúng loại Car/Motorcycle/Bicycle
        }
        else{
            PT[i] = nullptr;
        }
    }
}
BaiDoXe& BaiDoXe::operator=(const BaiDoXe& park){//copy ca hai cai tren, hinh nhu vay
    if(this == &park){ 
        return *this; //Neu da gan roi thi thoi
    }
    //chua thi bo cai cu di roi copy lai
    if(PT!=nullptr){
        for(int i = 0; i<Capacity;i++){
            delete PT[i];
            PT[i] = nullptr;
        }
        delete[] PT; //Giai phong mang cu
        PT = nullptr;
    }

    ID_BaiDoXe = park.ID_BaiDoXe;
    KichCo = park.KichCo;
    SoLuong_PT = park.SoLuong_PT;
    Capacity = park.Capacity;
    PT = new PhuongTien*[Capacity]; 
    for(int i = 0; i<Capacity;i++){ //copy lai du lieu neu ma ko rong
        if(i < SoLuong_PT && park.PT[i] != nullptr){
            PT[i] = park.PT[i]->Copy();
        }
        else{
            PT[i] = nullptr;
        }
    }
    return *this;
}

int BaiDoXe::LayMa()const{
    return ID_BaiDoXe;
}
bool BaiDoXe::DaDay() const{
    return SoLuong_PT >= Capacity; //check neu ma DaDay hay chua, true = day, false = chua
    //vi da co Capacity de check S/M/L roi nen ko can int "Cap = (KichCo=='S')? 1 : (KichCo=='M')? 2 : 3;""
}
bool BaiDoXe::ThemXe(PhuongTien* v){
    if(SoLuong_PT>=Capacity){ 
        resize(Capacity * 2); //De bai yeu cau neu day bai do roi thi mo rong 
    }
    PT[SoLuong_PT] = v; //Mang con tro -> new
    SoLuong_PT++;
    return true;
    //return false; <- bo false di do yeu cau ko cho loi nua v:
}
int BaiDoXe::Index_PT(int MaXe)const{
    for(int i = 0; i< SoLuong_PT;i++){
        if(PT[i]!= nullptr && PT[i]->LayMaXe() == MaXe){ //Chuyen PT[i].LayMaXe() thanh PT[i]->LayMaXe() do la mang con tro
            return i;//tra ve chi so index
        }
    }
    return -1;
}
bool BaiDoXe::XoaXe(int MaXe){
    int id = Index_PT(MaXe);//tim xe theo id trong mang
    if(id==-1){
        return false;
    }

    delete PT[id]; //Giai phong mang da roi moi gan them duoc
    PT[id] = nullptr;
    for(int i = 0;i< SoLuong_PT-1;i++){//loại trừ bãi đỗ cuối do ko cần đẩy lùi cái đó
        PT[i] = PT[i+1];
    }

    PT[SoLuong_PT - 1] = nullptr;
    SoLuong_PT--;
    return true;
}
void BaiDoXe::HienThi()const{
    std::cout << "Bai: " << ID_BaiDoXe << "(" << KichCo << ")"
              << "||So xe: " << SoLuong_PT << "/" << Capacity << '\n'; 
    for(int i = 0; i < SoLuong_PT;i++){
        if(PT[i]!=nullptr){
            PT[i]->HienThi();
        }
    }
}
bool BaiDoXe::CoLoai(std::string Loai, int& dem, double& tong) const{
    dem = 0; tong = 0;
    for(int i = 0; i < SoLuong_PT; i++){
        if(PT[i]->LayLoaiXe() == Loai && PT[i]){
            dem++;
            tong+=PT[i]->TinhPhi();
        }
    }
    return dem > 0;
}
void BaiDoXe::resize(int NewCapacity){
    PhuongTien** NewPT = new PhuongTien*[NewCapacity]; //Truyen cac du lieu vao mot mang moi, copy cac du lieu, xoa mang cu roi cap nhat Capacity
    for(int i = 0; i<NewCapacity;i++){ 
        if(i < SoLuong_PT && i < Capacity){
            NewPT[i] = PT[i]; //Gan lai cac gia tri cu (phuong tien)
        }
        else{
            NewPT[i] = nullptr;
        }
    }
    delete[] PT;
    PT = NewPT;
    Capacity = NewCapacity;
}



class SystemInterface{
    private: 
    //static const int BaiDo_Max = 10;
    //BaiDoXe baidoxe[BaiDo_Max];
    int DoChua_BaiDo;
    int SoLuong_BaiDo;
    BaiDoXe** baidoxe;//Tuong tu nhu o tren

    public:
    SystemInterface();
    //Rule of your mom
    ~SystemInterface();
    SystemInterface(const SystemInterface& SI);
    SystemInterface& operator=(const SystemInterface& SI);
    //___________________________________________________________________
    void runMenu();
    bool isParkIDExists(int pID) const;
    bool isVehicleIDExists(int vID) const;
    int generateRandomID() const;
    void ResizeSystem(int NewCapacity); // mo rong suc chua bai do
    //___________________________________________________________________
    void TaoBaiDo();
    void ThemXe();
    void XoaBaiDo();
    void LayXeRa();
    void HienThiTatCa();
    void HienThiTheoBai();
    void LietKeXeTheoLoai();
    void PhiTrungBinh();
};

SystemInterface::SystemInterface(){
    SoLuong_BaiDo = 0;
    DoChua_BaiDo = 5;
    baidoxe = new BaiDoXe*[DoChua_BaiDo];
    for(int i = 0; i < DoChua_BaiDo;i++){
        baidoxe[i] = nullptr;
    }
}

SystemInterface::~SystemInterface(){
    if(baidoxe!=nullptr){
        for(int i = 0; i < DoChua_BaiDo;i++){
            delete baidoxe[i]; 
            baidoxe[i] = nullptr;
        }
        delete baidoxe;
        baidoxe = nullptr;
    }
}
SystemInterface::SystemInterface(const SystemInterface& SI){ //gan toan bo du lieu cua bai do xe cu -> moi
    DoChua_BaiDo = SI.DoChua_BaiDo;
    SoLuong_BaiDo = SI.SoLuong_BaiDo;

    baidoxe = new BaiDoXe*[DoChua_BaiDo];
    for(int i = 0; i<DoChua_BaiDo;i++){ //copy lai du lieu neu ma ko rong
        if(i < SoLuong_BaiDo && SI.baidoxe[i] != nullptr){
            baidoxe[i] = new BaiDoXe(*(SI.baidoxe[i]));
        }
        else{
            baidoxe[i] = nullptr;
        }
    }
}
SystemInterface& SystemInterface::operator=(const SystemInterface& SI){//copy ca hai cai tren, hinh nhu vay
    if(this == &SI){ 
        return *this; //Neu da gan roi thi thoi
    }
    //chua thi bo cai cu di roi copy lai
    if(baidoxe!=nullptr){
        for(int i = 0; i < DoChua_BaiDo;i++){
            delete baidoxe[i]; 
            baidoxe[i] = nullptr;
        }
        delete baidoxe;
        baidoxe = nullptr;
    }

    DoChua_BaiDo = SI.DoChua_BaiDo;
    SoLuong_BaiDo = SI.SoLuong_BaiDo;

    baidoxe = new BaiDoXe*[DoChua_BaiDo];
    for(int i = 0; i<DoChua_BaiDo;i++){ //copy lai du lieu neu ma ko rong
        if(i < SoLuong_BaiDo && SI.baidoxe[i] != nullptr){
            baidoxe[i] = new BaiDoXe(*(SI.baidoxe[i]));
        }
        else{
            baidoxe[i] = nullptr;
        }
    }

    return *this;
}

void SystemInterface::ResizeSystem(int NewCapacity){
    BaiDoXe** Newbaido = new BaiDoXe*[NewCapacity];//nhu phan resize o tren 
        for(int i = 0; i < NewCapacity; i++){
            if(i < SoLuong_BaiDo && i < DoChua_BaiDo){
                Newbaido[i] = baidoxe[i]; 
            }
            else{
                Newbaido[i] = nullptr;
            }
        }
    delete[] baidoxe;
    baidoxe = Newbaido;
    DoChua_BaiDo = NewCapacity;
    }

bool SystemInterface::isParkIDExists(int pID) const{
    for(int i = 0; i < SoLuong_BaiDo;i++){
        if(baidoxe[i]->LayMa() == pID && baidoxe[i]!=nullptr){
            return true;
        }
    }
    return false;
}
bool SystemInterface::isVehicleIDExists(int vID) const{
    for(int i = 0; i < SoLuong_BaiDo;i++){
        if(baidoxe[i]->Index_PT(vID) != -1){//Index_PT return -1 neu ko co
            return true;
        }
    }
    return false;
}
int SystemInterface::generateRandomID() const{
    srand(time(NULL));
    int id = rand();
    return id;
}
void SystemInterface::TaoBaiDo(){
        if(SoLuong_BaiDo>=DoChua_BaiDo){
            ResizeSystem(DoChua_BaiDo*2);
        }
        int Ma;
        char KT;
        std::cout << "Ma bai: ";
        while (!(std::cin >> Ma)){//dung cho int/so 
            std::cin.clear();
            std::cin.ignore();
            std::cout << "Du lieu khong hop le. Nhap lai ma bai: ";
        }   
        if(isParkIDExists(Ma)){
            Ma = generateRandomID();
            while(isParkIDExists(Ma)){//de phong van tao ra ma da ton tai roi;
                Ma = generateRandomID();
            }
            std::cout<< "Ma bai da ton tai. Ma moi duoc gan se la: " << Ma << '\n';
        }

        std::cout << "Kich Co(S/M/L): ";
        std:: cin >> KT;
        while (KT != 'S' && KT != 'M' && KT != 'L') {
            std::cout << "Kich co khong hop le. Nhap lai: ";
            std::cin >> KT;
        }

        baidoxe[SoLuong_BaiDo] = new BaiDoXe(Ma,KT);
        SoLuong_BaiDo++;
    std::cout<< "Da Tao Bai\n";
}
void SystemInterface::ThemXe(){
            if(SoLuong_BaiDo==0){
                std::cout<< "Chua co bai do. Hay tao mot bai truoc.\n";
                return;
            }
            int MaXe;
            int GioVao;
            int ThoiGianDo;
            //std::string LoaiXe;
            char LoaiXe; //"C"/"M"/"B"

            std::cout << "Ma xe: ";
            while (!(std::cin >> MaXe)){
                std::cin.clear();
                std::cin.ignore();
                std::cout << "Du lieu khong hop le. Nhap lai ma xe: ";
            }
            if(isVehicleIDExists(MaXe)){
                MaXe = generateRandomID();
                while(isVehicleIDExists(MaXe)){//de phong van tao ra ma da ton tai roi;
                    MaXe = generateRandomID();
                }
            std::cout<< "Ma xe da ton tai. Ma moi duoc gan se la: " << MaXe << '\n';
        }   

            std::cout << "Loai (Car(C)/Motorcycle(M)/Bicycle(B)): "; std::cin >> LoaiXe;
            LoaiXe = std::toupper(LoaiXe);
            while (LoaiXe != 'C' && LoaiXe != 'M' && LoaiXe != 'B'){
                std::cout << "Loai xe khong hop le. Nhap lai: ";
                std::cin >> LoaiXe;
            }
            std::cout << "Gio vao (0-23): ";
            while (!(std::cin >> GioVao) || GioVao<0 || GioVao > 23){
                std::cin.clear();
                std::cin.ignore();
                std::cout << "Du lieu khong hop le. Nhap lai gio vao: ";
            }

            std::cout << "Thoi gian do (1-23): ";
            while (!(std::cin >> ThoiGianDo) || ThoiGianDo<1 || ThoiGianDo > 23){
                std::cin.clear();
                std::cin.ignore();
                std::cout << "Du lieu khong hop le. Nhap lai thoi gian do: ";
            }

            //PhuongTien v(MaXe,LoaiXe,GioVao,ThoiGianDo); <- Khong dung den nua tai gio co 3 lop xe con
            PhuongTien* v = nullptr;
            if(LoaiXe=='C'){
                int seats;
                std::cout << "So cho ngoi: ";
                while (!(std::cin >> ThoiGianDo) || seats<1){
                    std::cin.clear();
                    std::cin.ignore();
                    std::cout << "Du lieu khong hop le. Nhap lai so cho ngoi: ";
                }   
                v = new Car(MaXe, GioVao, ThoiGianDo, seats);

            }
            if(LoaiXe=='M'){
                int capacity;
                std::cout << "Dung tich xi lanh (cc): ";
                while (!(std::cin >> ThoiGianDo) || capacity<1){
                    std::cin.clear();
                    std::cin.ignore();
                    std::cout << "Du lieu khong hop le. Nhap lai dung tich: ";
                }   
                v = new Motorbike(MaXe, GioVao, ThoiGianDo, capacity);

            }
            if(LoaiXe=='C'){
                int check;
                std::cout << "Xe dien hay thuong? (1 = dien, 0 = thuong): ";
                while (!(std::cin >> check) || (check!=0 && check!=1)){
                    std::cin.clear();
                    std::cin.ignore();
                    std::cout << "Du lieu khong hop le. Nhap lai (1/0): ";
                }   
                v = new Bicycle(MaXe, GioVao, ThoiGianDo, check==1); //check xem neu co phai xe dien hay ko

            }
            bool DaThem = false;
            for(int i=0;i<SoLuong_BaiDo;i++){
                if(baidoxe[i]->ThemXe(v)){
                    std::cout << "Da them xe " << MaXe << " vao bai " << baidoxe[i]->LayMa() 
                    << " || Kinh phi: " << std::fixed << std::setprecision(2) << v->TinhPhi() << '\n'; //v.TinhPhi() -> v->TinhPhi() (gọi ảo)
                    break;
                }
                //return; <- lỡ cho return vào đây lmaoo
            }
            //Nếu không bãi nào nhận xe thì phải tự giải phóng để tránh rò rỉ bộ nhớ
            if(!DaThem){
                delete v; // delete qua con trỏ lớp cơ sở -> an toàn nhờ destructor ảo
                v = nullptr;
            }
}
void SystemInterface::XoaBaiDo(){
    int MaBai;
    std::cout<< "Ma bai do can xoa: ";
    while (!(std::cin >> MaBai)){
        std::cin.clear();
        std::cin.ignore();
        std::cout << "Du lieu khong hop le. Nhap lai ma bai: ";
    }
    int id = -1;
    for(int i = 0; i<SoLuong_BaiDo;i++){
        if(baidoxe[i]->LayMa() == MaBai){
            id = i;
            break;
        }
    }

    if(id!=-1){
        delete baidoxe[id]; // <- ~BaiDoXe() -> giải phóng toàn bộ xe bên trong bãi
        baidoxe[id] = nullptr;
        for(int i = id; i<SoLuong_BaiDo-1;i++){//-1 để không bị tràn khi đọc baidoxe[i+1]
            baidoxe[i] = baidoxe[i+1];
        }
        baidoxe[SoLuong_BaiDo-1]=nullptr;
        SoLuong_BaiDo--;
        std::cout<< "Xoa bai do thanh cong.\n";
    }
    else{
        std::cout<< "Bai do khong ton tai.\n";
    }

}
void SystemInterface::LayXeRa(){
    int MaXe;
    std::cout << "Nhap ma xe can lay ra: ";
    while (!(std::cin >> MaXe)){
        std::cin.clear();
        std::cin.ignore();
        std::cout << "Du lieu khong hop le. Nhap lai ma xe: ";
    }

    bool check = false;
    for(int i = 0; i < SoLuong_BaiDo;i++){
        if(baidoxe[i]->XoaXe(MaXe)){ //bên trong XoaXe dùng delete qua PhuongTien* => kích hoạt destructor ảo
            check = true;
            break;
        }
    }

    if(check){
        std::cout<<"Da lay xe\n";
    }
    else{
        std::cout<<"Xe khong ton tai\n";
    }

}
void SystemInterface::HienThiTatCa(){
    if(SoLuong_BaiDo > 0){
        for(int i = 0; i<SoLuong_BaiDo;i++){
            baidoxe[i]->HienThi();
            std::cout << "----------------\n";
        }
    }
    else{
        std::cout<< "Khong co bai do\n";
    }
}
void SystemInterface::HienThiTheoBai(){
    int MaBai;
    std::cout << "Nhap ma bai: ";
        while (!(std::cin >> MaBai)){
            std::cin.clear();
            std::cin.ignore();
            std::cout << "Du lieu khong hop le. Nhap lai ma bai: ";
        } 
    bool check = false;
    for(int i = 0; i<SoLuong_BaiDo;i++){
        if(baidoxe[i]->LayMa() == MaBai){
            baidoxe[i]->HienThi();
            check = true;
        }
    }
    if(!check){
        std::cout << "Ko tim thay bai\n";
    }
}
void SystemInterface::LietKeXeTheoLoai(){
    std::string LoaiXe;
    std::cout << "Loai xe can tim: ", std::cin >> LoaiXe;
    while (LoaiXe != "Car" && LoaiXe != "Motorcycle" && LoaiXe != "Bicycle"){
        std::cout << "Loai xe khong hop le. Nhap lai: ";
        std::cin >> LoaiXe;
    }
    int DemTong = 0;


    for(int i = 0; i < SoLuong_BaiDo;i++){
        int dem;
        double tong;//ko can dem = 0, tong = 0 vi cho vao CoLoai() roi
        if(baidoxe[i]->CoLoai(LoaiXe,dem,tong)){
            baidoxe[i]->HienThi();
            DemTong++;
        }
    }
    if(DemTong==0){
        std::cout<< "Khong tim thay loai xe\n";
    }

}
void SystemInterface::PhiTrungBinh(){
    std::string LoaiXe[3] = {"Car","Motorcycle","Bicycle"};
    for(int i = 0; i<3;i++){
        int dem = 0;
        double tong = 0;
        for(int j = 0; j < SoLuong_BaiDo; j++){
            int d;
            double s;
            if(baidoxe[j]->CoLoai(LoaiXe[i],d,s) && d>0){ //CoLoai gọi TinhPhi() ảo => mỗi loại xe tính phí theo công thức riêng
                dem+=d;
                tong+=s;
            }
        }
        if(dem!=0){
            std::cout<< LoaiXe[i] << " co " << dem << " xe" << '\n'
            << "||Phi trung binh: " << std::fixed << std::setprecision(2) << tong/dem << '\n';
        }
        else{
            std::cout << "Khong co '" << LoaiXe[i] << "'\n"; 
        }
    }
}

void SystemInterface::runMenu(){
    int chon;
    do{
        std::cout << "---------------Quan Ly Bai Do Xe---------------" << '\n'
        << "1. Tao bai do\n"
        << "2. Them xe\n"
        << "3. Xoa bai do\n"
        << "4. Lay xe ra\n"
        << "5. Hien thi tat ca bai do\n"
        << "6. Hien thi xe theo bai\n"
        << "7. Liet ke xe theo loai\n"
        << "8. Bao cao phi trung binh\n"
        << "9. Thoat\n"
        << "-----------------------------------------------\n";
        std::cout << "Chon: ";
        std::cin >> chon;
        switch(chon){ //Bang cach nao do khi ma dung switch thi ko viet duoc ma vao nhu thuong?
        case 1:
            TaoBaiDo();
            break;
        case 2:
            ThemXe();
            break;
        case 3:
            XoaBaiDo();
            break;
        case 4:
            LayXeRa();
            break;
        case 5:
            HienThiTatCa();
            break;
        case 6:
            HienThiTheoBai();
            break;
        case 7:
            LietKeXeTheoLoai();
            break;
        case 8:
            PhiTrungBinh();
            break;
        case 9:
            std::cout<< "Goodbye gay";
            break;
        default:
            std::cout<< "No";
            return;
        }
    }while(chon!=9);
}


int main(){
    SystemInterface Ui;
    Ui.runMenu(); //Khi Ui ra khỏi phạm vi, ~SystemInterface() -> ~BaiDoXe() -> delete PhuongTien* (destructor ảo): dọn sạch bộ nhớ
    return 0;
}