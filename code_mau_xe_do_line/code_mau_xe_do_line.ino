int traiOut1 = 6; //in1
int traiOut2 = 7; //in2
int phaiOut1 = 8; //in3
int phaiOut2 = 9; //in4 //chân nối vào mạch động cơ
int speedStop = 0; // dừng động cơ
int speedMax = 255;// tốc độ tối đa
int speedRun = 150;// tốc độ chạy
int trangThaiTruocDo = 0;
//động cơ hoạt động ổn định ở giá trị từ 150 đến 250
void setup() {
  Serial.begin(9600);
  pinMode(traiOut1, OUTPUT);//Set chân out1 của dc A là output
  pinMode(traiOut2, OUTPUT);//Set chân out2 của dc A là output
  pinMode(phaiOut1, OUTPUT);//Set chân out3 của dc B là output
  pinMode(phaiOut2, OUTPUT);//Set chân out4 của dc B là output
// xét chân output của động cơ
  pinMode(A1, INPUT);//Set chân cảm biến 1 là input
  pinMode(A2, INPUT);//Set chân cảm biến 2 là input
  pinMode(A3, INPUT);//Set chân cảm biến 3 là input //xét chân cắm cảm biến dò line
  pinMode(A4, INPUT);//Set chân cảm biến 4 là input
  pinMode(A5, INPUT);//Set chân cảm biến 5 là input
}

void loop(){
  xoayPhai(150);
}

void doline(){ //tạo các điều kiện cho cảm biến dò line
  int spd = 220;
  if(duDoanTrangThai(trangThai5CamBien()) == -2){
    xoayPhai(spd);
    
  }
  else if (duDoanTrangThai(trangThai5CamBien()) == -1)
  {
    xoayPhai(spd);
   
  }
  else if (duDoanTrangThai(trangThai5CamBien()) == 0)
    diThang(spd);
  else if (duDoanTrangThai(trangThai5CamBien()) == 1)
  {
    xoayTrai(spd);
    
  }
  else if (duDoanTrangThai(trangThai5CamBien()) == 2){
    xoayTrai(spd);
    
  }
  else
    diThang(spd);  
}
int IFSensor(int PinNumb)
{
  //ko co line là 0
  if (!digitalRead(PinNumb))
    return 1;
  else 
    return 0;
}

int trangThai5CamBien() 
{
  int sens1 = IFSensor(A1);
  int sens2 = IFSensor(A2);
  int sens3 = IFSensor(A3);
  int sens4 = IFSensor(A4);
  int sens5 = IFSensor(A5);
  if(sens1 == 1)
    return -2;
  else if(sens2 == 1)
    return -1;
  else if(sens3 == 1)
    return 0;
  else if(sens4 == 1)
    return 1;
  else if (sens5 == 1)
    return 2;
  else
    return 0;
}
int duDoanTrangThai(int trangThaiHienTai) //PID
{
  int doLech;
  doLech = trangThaiHienTai - trangThaiTruocDo;
  if(abs(doLech)>=1)
  {
    trangThaiTruocDo = trangThaiHienTai;
    return trangThaiHienTai;
  }
  else
  {
    return trangThaiTruocDo;
  }
}
void xoayTrai(int spd) // điều chỉnh hướng đi và tốc độ cho động cơ 
{
  speedRun = spd;
  analogWrite(traiOut1,-speedRun);
  analogWrite(traiOut2,speedRun);
  analogWrite(phaiOut1,-speedRun);
  analogWrite(phaiOut2,speedRun);
  
}

void xoayPhai(int spd)
{
  speedRun = spd;
  analogWrite(traiOut1,speedRun);
  analogWrite(traiOut2,-speedRun);
  analogWrite(phaiOut1,speedRun);
  analogWrite(phaiOut2,-speedRun);
 
  
}

void diThang(int spd)
{
  speedRun = spd;
  analogWrite(traiOut1,speedRun);
  analogWrite(traiOut2,0);
  analogWrite(phaiOut1,0);
  analogWrite(phaiOut2,speedRun);
}
void diLui(int spd)
{
  speedRun = spd;
  analogWrite(traiOut1,0);
  analogWrite(traiOut2,speedRun);
  analogWrite(phaiOut1,speedRun);
  analogWrite(phaiOut2,0);
}
void xoayTrai1Ben(int spd)
{
  spd=200;
  speedRun = spd;
  analogWrite(traiOut1,0);
  analogWrite(traiOut2,speedRun);
  analogWrite(phaiOut1,0);
  analogWrite(phaiOut2,-speedRun);
  delay(180);
}
void xoayPhai1Ben(int spd)
{
  spd=200;
  speedRun = spd;
  analogWrite(traiOut1,-speedRun);
  analogWrite(traiOut2,0);
  analogWrite(phaiOut1,speedRun);
  analogWrite(phaiOut2,0);
  delay(180); // tạo thời gian dừng 
}
