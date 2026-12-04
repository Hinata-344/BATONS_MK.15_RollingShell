//Lesson 31-1 6軸モーションセンサ
//3軸ジャイロスコープ・3軸加速度センサ モジュール
//ジャイロセンサで検知したデータをシリアルモニタに表示
//https://omoroya.com/

// 電子部品
// MPU-0650使用のGY-521基板

//ライブラリインクルード
#include <Wire.h>
const int IN1 = 2;
const int IN2 = 3;
const int IN3 = 5;
const int IN4 = 6;
//const int RES_PIN1 = 4;    //output
//const int RES_PIN2 = 2;    //output
//const int TOUCH_PIN1 = 7;  //input
//const int TOUCH_PIN2 = 8;  //input
const int CENTERX_VALUE = -1.0;
int last = 0;  //0:なし 1:go 2:back
int speed = 180;
int16_t ax;  //符号付き整数を格納する16ビットの変数型の設定
int16_t ay;
float axg;
float ayg;
enum Direction { GO,
                 BACK,
                 RIGHT,
                 LEFT,
                 STOP };
enum Push { FRONT,
            REAR,
            NOT };
void acc() {
  Wire.beginTransmission(0x68);      //アドレス0x68指定でMPU-6050を選択、送信処理開始
  Wire.write(0x3B);                  //ACCEL_XOUT_Hレジスタのアドレス指定
  Wire.endTransmission(false);       //false設定で接続維持
  Wire.requestFrom(0x68, 14, true);  //MPU-6050に対して14byte分データを要求、I2Cバス開放
  //シフト演算と論理和で16bitのデータを変数に格納
  //ax～gzまで、16bit(2byte) × 7 = 14byte
  ax = Wire.read() << 8 | Wire.read();  //x軸の加速度の読み取り 16bit
  ay = Wire.read() << 8 | Wire.read();  //y軸の加速度の読み取り 16bit
  axg = ax / 16384.0;
  ayg = ay / 16384.0;
  Serial.print(axg);
  Serial.print(" g,  ");  //1LSBを加速度(G)に換算してシリアルモニタに表示
  Serial.print(ayg);
  Serial.println(" g,  ");  //1LSBを加速度(G)に換算してシリアルモニタに表示
}
void move(Direction direction, bool ONF) {
  switch (direction) {
    case GO:
      Serial.println("GO");
      analogWrite(IN1, 0);
      analogWrite(IN2, speed);
      analogWrite(IN3, 0);
      analogWrite(IN4, speed);
      break;
    case BACK:
      Serial.println("BACK");
      analogWrite(IN1, speed);
      analogWrite(IN2, 0);
      analogWrite(IN3, speed);
      analogWrite(IN4, 0);
      break;
    case RIGHT:
      Serial.println("RIGHT");
      analogWrite(IN1, 0);
      analogWrite(IN2, speed);
      analogWrite(IN3, speed);
      analogWrite(IN4, 0);
      break;
    case LEFT:
      Serial.println("LEFT");
      analogWrite(IN1, speed);
      analogWrite(IN2, 0);
      analogWrite(IN3, 0);
      analogWrite(IN4, speed);
      break;
    case STOP:
      Serial.println("STOP");
      analogWrite(IN1, 0);
      analogWrite(IN2, 0);
      analogWrite(IN3, 0);
      analogWrite(IN4, 0);
      break;
  }
  /*if (speed > 0 && ONF == true) {
    speed -= 1;
    delay(10);
  }
  if (speed <= 70) {
    speed = 0;
    last = 0;
  }*/
}
/*Push touch() {
  //前==================
  int count = 0;
  digitalWrite(RES_PIN1, HIGH);
  while (!digitalRead(TOUCH_PIN1) == HIGH) {
    count++;
  }
  delayMicroseconds(500);
  //Serial.println(count);
  digitalWrite(RES_PIN1, LOW);
  delayMicroseconds(500);
  if (count > 0) {
    Serial.println("Touch1_ON");
    return FRONT;
  }
  //後ろ===================
  count = 0;
  digitalWrite(RES_PIN2, HIGH);
  while (!digitalRead(TOUCH_PIN2) == HIGH) {
    count++;
    delayMicroseconds(1);
  }
  delayMicroseconds(500);
  //Serial.println(count);
  digitalWrite(RES_PIN2, LOW);
  delayMicroseconds(500);
  if (count > 0) {
    Serial.println("Touch2_ON");
    return REAR;
  } else {
    return NOT;
    Serial.println("Touch_OFF");
  }
}*/
void control() {
  acc();
  /*if (touch() == FRONT) {  //前が押された
    last = 2;
    speed = 180;
    move(BACK, true);
  } else if (touch() == REAR) {  //後ろが押された
    last = 1;
    speed = 180;
    move(GO, true);
  } else */
  if (ayg >= 0.4) {  //前
    last = 2;
    speed = 150;
    move(BACK, false);
  } else if (ayg <= -0.4) {  //後ろ
    last = 1;
    speed = 150;
    move(GO, false);
  } else if (axg >= 0.4) {  //右
    last = 0;
    speed = 150;
    move(RIGHT, false);
  } else if (axg <= -0.4) {  //左
    last = 0;
    speed = 150;
    move(LEFT, false);
  } else {
    move(STOP, false);
  }
  /*if (last == 1) {
    move(GO, true);
  } else if (last == 2) {
    move(BACK, true);
  }*/
}
void setup() {
  Serial.begin(115200);  //シリアル通信のデータ転送レートを設定しポート開放
  Serial.println("--- Started ---");

  Wire.begin();  //I2C通信開始
  // センサ開始動作
  Wire.beginTransmission(0x68);  //アドレス0x68指定でMPU-6050を選択、送信処理開始
  Wire.write(0x6B);              //MPU6050_PWR_MGMT_1レジスタのアドレス指定
  Wire.write(0x00);              //0を書き込むことでセンサ動作開始
  Wire.endTransmission();        //スレーブデバイスに対する送信を完了
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  //pinMode(RES_PIN1, OUTPUT);
  //pinMode(RES_PIN2, OUTPUT);
  //pinMode(TOUCH_PIN1, INPUT);
  //pinMode(TOUCH_PIN2, INPUT);
}

void loop() {
  control();
  delay(10);
}
