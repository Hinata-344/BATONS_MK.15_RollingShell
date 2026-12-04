# BATONS MK.15 — RollingShell

傾きを感じて、中身の水平を保とうとする円筒ロボット。

<img src="images/main.jpg" width="420" alt="MK.15">

- 資料の日付: 2023-04-18
- 作者: 三好陽向 (Hinata Miyoshi)

## 概要

- 加速度センサー(MPU-6050 / GY-521)で傾きを検知
- 0.4G以上傾くと、その向きに応じてモーターを回す
- 斜面上でも水平を維持する機能

## ハードウェア

| 項目 | 内容 |
|---|---|
| 加速度センサー | MPU-6050 (I2C, 0x68) |
| モーター制御(PWM) | D2 / D3 / D5 / D6 |

## プログラム

- [`firmware/RollingShell/RollingShell.ino`](firmware/RollingShell/RollingShell.ino) — 水平維持

使用ライブラリ: Wire

Pagesで保管していたコードを `.ino` に書き出したもの。再ビルドは未確認。

## 3Dモデル

- [`models/snail_1.stl`](models/snail_1.stl)
- [`models/snail_6.stl`](models/snail_6.stl)
- [`models/snail_7.stl`](models/snail_7.stl)
- [`models/snail.stl`](models/snail.stl)

## ギャラリー

<img src="images/01.jpg" width="420">
<img src="images/02.jpg" width="420">
<img src="images/03.jpg" width="420">
<img src="images/04.jpg" width="420">

## 補足

- センサー読み取り部分はコード冒頭に記載の教材 (omoroya.com) をベースにしている

## BATONSシリーズ

[MK.1](https://github.com/Hinata-344/BATONS_MK.1_FOS) / [MK.2](https://github.com/Hinata-344/BATONS_MK.2) / [MK.3](https://github.com/Hinata-344/BATONS_MK.3_MAICR) / [MK.4](https://github.com/Hinata-344/BATONS_MK.4_QWPR) / [MK.5](https://github.com/Hinata-344/BATONS_MK.5_Tricycle) / [MK.6](https://github.com/Hinata-344/BATONS_MK.6_QuickBlast) / [MK.7](https://github.com/Hinata-344/BATONS_MK.7_RhinoBike) / [MK.8](https://github.com/Hinata-344/BATONS_MK.8_BigLion) / [MK.9](https://github.com/Hinata-344/BATONS_MK.9_TankGun) / [MK.10](https://github.com/Hinata-344/BATONS_MK.10_WildRush) / [MK.11](https://github.com/Hinata-344/BATONS_MK.11_Diablo) / [MK.12](https://github.com/Hinata-344/BATONS_MK.12_Advance) / [MK.13](https://github.com/Hinata-344/BATONS_MK.13_TinyCompanion) / [MK.14](https://github.com/Hinata-344/BATONS_MK.14_Tony2) / **MK.15** / [MK.16](https://github.com/Hinata-344/BATONS_MK.16_SparkleChaser) / [MK.17](https://github.com/Hinata-344/BATONS_MK.17_Beak) / [MK.18](https://github.com/Hinata-344/BATONS_MK.18_Gobbler) / [MK.19](https://github.com/Hinata-344/BATONS_MK.19)
