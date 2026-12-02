# ArduPilot (Copter) 全量日志表索引（共 325 张）

本索引由 `scripts/sync_from_ardupilot.py` 自动从 `D:\github\ardupilot` 源码提取生成。

> 若目标单表 `.md` 尚未在本目录生成，可直接运行 `python .agents/skills/ardupilot-log-guide/scripts/lookup_msg.py <表名>` 实时查询（自动兼容 `BARO0`、`XKF10` 等分表名）；或在终端运行一次 `python .agents/skills/ardupilot-log-guide/scripts/sync_from_ardupilot.py` 将全量 325 张表一次生成到本目录。

## 表名与 `table_split` 映射总览

- **可拆实例表**：在 `ArduPilotLog` 开启 `table_split` 后，库内表名会变成 `<基名><实例号>`（如 `BARO0`、`XKF10`），**查询单表文档时请去掉末尾实例号找 `<基名>.md`**。
- **固定表名**：即使表名末尾带数字（如 `RCI2`、`AHR2`、`BCL2`、`IMU2`），也**不会再拆**，直接读同名文档即可。

| 源码表名 | ArduPilotLog 表名形态 | 拆分键 | 所属专题 | 说明 |
| :--- | :--- | :--- | :--- | :--- |
| [ACC](./ACC.md) | **可拆**: `ACC0`, `ACC1`, ... | `I` | `02_imu_vibe_fft` | IMU accelerometer data |
| [ADSB](./ADSB.md) | 固定: `ADSB` | - | `05_attitude_rate_pid` | Automatic Dependent Serveillance - Broadcast detected vehicle information |
| [AERG](./AERG.md) | 固定: `AERG` | - | - | Aeron PLX GNSS status and accuracy (GPS_PARA + EXTD_GNSS) |
| [AERN](./AERN.md) | 固定: `AERN` | - | - | Aeron PLX fused navigation solution (NAV_PARA1) |
| [AERS](./AERS.md) | 固定: `AERS` | - | - | Aeron PLX raw sensor data (SENS_PARA) |
| [AHR2](./AHR2.md) | 固定: `AHR2` | - | `03_ekf_nav` | Backup AHRS data |
| [AIS1](./AIS1.md) | 固定: `AIS1` | - | - | Contents of 'position report' AIS message, see: https://gpsd.gitlab.io/gpsd/AIVDM.html#_types_1_2_and_3_position_report_class_a |
| [AIS4](./AIS4.md) | 固定: `AIS4` | - | - | Contents of 'Base Station Report' AIS message, see: https://gpsd.gitlab.io/gpsd/AIVDM.html#_type_4_base_station_report |
| [AIS5](./AIS5.md) | 固定: `AIS5` | - | - | Contents of 'static and voyage related data' AIS message, see: https://gpsd.gitlab.io/gpsd/AIVDM.html#_type_5_static_and_voyage_related_data |
| [AISR](./AISR.md) | 固定: `AISR` | - | - | Raw AIS AVDIM messages contents, see: https://gpsd.gitlab.io/gpsd/AIVDM.html#_aivdmaivdo_sentence_layer |
| [ANG](./ANG.md) | 固定: `ANG` | - | `05_attitude_rate_pid` | Attitude control attitude |
| [AOA](./AOA.md) | 固定: `AOA` | - | - | Angle of attack and Side Slip Angle values |
| [ARHS](./ARHS.md) | 固定: `ARHS` | - | - | helicopter AutoRotation Head Speed (ARHS) controller information |
| [ARM](./ARM.md) | 固定: `ARM` | - | `01_events_err_mode` | Arming status changes |
| [AROT](./AROT.md) | 固定: `AROT` | - | - | Helicopter AutoROTation (AROT) information |
| [ARSC](./ARSC.md) | 固定: `ARSC` | - | - | Helicopter AutoRotation Speed Controller (ARSC) information |
| [ARSP](./ARSP.md) | **可拆**: `ARSP0`, `ARSP1`, ... | `I` | `04_sensors_gps_mag` | Airspeed sensor data |
| [ASM1](./ASM1.md) | 固定: `ASM1` | - | - | AirSim simulation data |
| [ASM2](./ASM2.md) | 固定: `ASM2` | - | - | More AirSim simulation data |
| [ATDE](./ATDE.md) | 固定: `ATDE` | - | `05_attitude_rate_pid` | AutoTune data packet |
| [ATDH](./ATDH.md) | 固定: `ATDH` | - | - | Heli AutoTune data packet |
| [ATNH](./ATNH.md) | 固定: `ATNH` | - | - | Heli AutoTune |
| [ATSC](./ATSC.md) | 固定: `ATSC` | - | `05_attitude_rate_pid` | Scale factors for attitude controller |
| [ATSH](./ATSH.md) | 固定: `ATSH` | - | - | Heli AutoTune Sweep packet |
| [ATT](./ATT.md) | 固定: `ATT` | - | `03_ekf_nav`, `05_attitude_rate_pid` | Canonical vehicle attitude |
| [ATUN](./ATUN.md) | 固定: `ATUN` | - | `05_attitude_rate_pid` | Copter/QuadPlane AutoTune |
| [AUXF](./AUXF.md) | 固定: `AUXF` | - | `06_power_rc_esc_can` | Auxiliary function invocation information |
| [BARD](./BARD.md) | **可拆**: `BARD0`, `BARD1`, ... | `I` | `04_sensors_gps_mag` | Barometer dynamic data |
| [BARO](./BARO.md) | **可拆**: `BARO0`, `BARO1`, ... | `I` | `04_sensors_gps_mag` | Gathered Barometer data |
| [BAT](./BAT.md) | 固定: `BAT` | - | `06_power_rc_esc_can` | Gathered battery data |
| [BCL](./BCL.md) | **可拆**: `BCL0`, `BCL1`, ... | `Instance` | `06_power_rc_esc_can` | Battery cell voltage information |
| [BCL2](./BCL2.md) | **可拆**: `BCL20`, `BCL21`, ... | `Instance` | `06_power_rc_esc_can` | Battery cell voltage information |
| [BCN](./BCN.md) | 固定: `BCN` | - | `04_sensors_gps_mag` | Beacon information |
| [CAFD](./CAFD.md) | 固定: `CAFD` | - | `06_power_rc_esc_can` | CANFD Frame |
| [CAM](./CAM.md) | **可拆**: `CAM0`, `CAM1`, ... | `I` | `07_mission_fence_land` | Camera shutter information |
| [CAND](./CAND.md) | 固定: `CAND` | - | `06_power_rc_esc_can` | Info from GetNodeInfo request |
| [CANF](./CANF.md) | 固定: `CANF` | - | `06_power_rc_esc_can` | CAN Frame |
| [CANH](./CANH.md) | 固定: `CANH` | - | `06_power_rc_esc_can` | DroneCAN heartbeat status |
| [CANS](./CANS.md) | **可拆**: `CANS0`, `CANS1`, ... | `I` | `06_power_rc_esc_can` | CAN Bus Statistics |
| [CC](./CC.md) | **可拆**: `CC0`, `CC1`, ... | `Type` | `05_attitude_rate_pid` | Custom Controller data |
| [CMD](./CMD.md) | 固定: `CMD` | - | `07_mission_fence_land` | Uploaded mission command information |
| [CP](./CP.md) | **可拆**: `CP0`, `CP1`, ... | `Type` | `05_attitude_rate_pid` | Custom Controller data |
| [CSCU](./CSCU.md) | **可拆**: `CSCU0`, `CSCU1`, ... | `I` | `06_power_rc_esc_can` | Generic DroneCAN circuit status |
| [CSRV](./CSRV.md) | **可拆**: `CSRV0`, `CSRV1`, ... | `Id` | `06_power_rc_esc_can` | Servo feedback data |
| [CTUN](./CTUN.md) | 固定: `CTUN` | - | `05_attitude_rate_pid` | Control Tuning information |
| [D16](./D16.md) | **可拆**: `D160`, `D161`, ... | `Id` | - | Generic 16-bit-signed-integer storage |
| [D32](./D32.md) | **可拆**: `D320`, `D321`, ... | `Id` | - | Generic 32-bit-signed-integer storage |
| [DCM](./DCM.md) | 固定: `DCM` | - | - | DCM Estimator Data |
| [DFLT](./DFLT.md) | **可拆**: `DFLT0`, `DFLT1`, ... | `Id` | - | Generic float storage |
| [DMS](./DMS.md) | 固定: `DMS` | - | - | DataFlash-Over-MAVLink statistics |
| [DSF](./DSF.md) | 固定: `DSF` | - | `01_events_err_mode` | Onboard logging statistics |
| [DSTL](./DSTL.md) | 固定: `DSTL` | - | - | Deepstall Landing data |
| [DU16](./DU16.md) | **可拆**: `DU160`, `DU161`, ... | `Id` | - | Generic 16-bit-unsigned-integer storage |
| [DU32](./DU32.md) | **可拆**: `DU320`, `DU321`, ... | `Id` | - | Generic 32-bit-unsigned-integer storage |
| [EAHR](./EAHR.md) | 固定: `EAHR` | - | `03_ekf_nav` | External AHRS data |
| [EAHV](./EAHV.md) | 固定: `EAHV` | - | `03_ekf_nav` | External AHRS variances |
| [ECYL](./ECYL.md) | 固定: `ECYL` | - | - | EFI per-cylinder information |
| [EDT2](./EDT2.md) | **可拆**: `EDT20`, `EDT21`, ... | `Instance` | `06_power_rc_esc_can` | Status received from ESCs via Extended DShot telemetry v2 |
| [EFI](./EFI.md) | 固定: `EFI` | - | - | Electronic Fuel Injection system data |
| [EFI2](./EFI2.md) | 固定: `EFI2` | - | - | Electronic Fuel Injection system data - redux |
| [EFIS](./EFIS.md) | 固定: `EFIS` | - | - | Electronic Fuel Injection data - Hirth specific Status information |
| [ERR](./ERR.md) | 固定: `ERR` | - | `01_events_err_mode` | Specifically coded error messages |
| [ESC](./ESC.md) | **可拆**: `ESC0`, `ESC1`, ... | `Instance` | `06_power_rc_esc_can` | Feedback received from ESCs |
| [ESCX](./ESCX.md) | **可拆**: `ESCX0`, `ESCX1`, ... | `Instance` | `06_power_rc_esc_can` | ESC extended telemetry data |
| [EV](./EV.md) | 固定: `EV` | - | `01_events_err_mode` | Specifically coded event messages |
| [FCN](./FCN.md) | **可拆**: `FCN0`, `FCN1`, ... | `I` | `02_imu_vibe_fft` | Filter Center Message - per motor |
| [FCNS](./FCNS.md) | **可拆**: `FCNS0`, `FCNS1`, ... | `I` | `02_imu_vibe_fft` | Filter Center Message |
| [FENC](./FENC.md) | 固定: `FENC` | - | `07_mission_fence_land` | Fence status - development diagnostic message |
| [FHLD](./FHLD.md) | 固定: `FHLD` | - | `04_sensors_gps_mag` | FlowHold mode messages |
| [FHXY](./FHXY.md) | 固定: `FHXY` | - | `04_sensors_gps_mag` | Height estimation using optical flow sensor |
| [FILE](./FILE.md) | 固定: `FILE` | - | `01_events_err_mode` | File data |
| [FMT](./FMT.md) | 固定: `FMT` | - | `01_events_err_mode` | Message defining the format of messages in this file |
| [FMTU](./FMTU.md) | 固定: `FMTU` | - | `01_events_err_mode` | Message defining units and multipliers used for fields of other messages |
| [FNCE](./FNCE.md) | 固定: `FNCE` | - | `07_mission_fence_land` | currently loaded Geo Fence points |
| [FOLL](./FOLL.md) | 固定: `FOLL` | - | - | Follow library diagnostic data |
| [FTN](./FTN.md) | **可拆**: `FTN0`, `FTN1`, ... | `I` | `02_imu_vibe_fft` | Filter Tuning Message - per motor |
| [FTN1](./FTN1.md) | 固定: `FTN1` | - | `02_imu_vibe_fft` | FFT Filter Tuning |
| [FTN2](./FTN2.md) | **可拆**: `FTN20`, `FTN21`, ... | `Id` | `02_imu_vibe_fft` | FFT Noise Frequency Peak |
| [FTN3](./FTN3.md) | **可拆**: `FTN30`, `FTN31`, ... | `Id` | `02_imu_vibe_fft` | Additional FFT Noise Frequency Peak |
| [FTNS](./FTNS.md) | **可拆**: `FTNS0`, `FTNS1`, ... | `I` | `02_imu_vibe_fft` | Filter Tuning Message |
| [FTSF](./FTSF.md) | **可拆**: `FTSF0`, `FTSF1`, ... | `C` | `06_power_rc_esc_can` | Feetech UAVCAN servo feedback |
| [GLT](./GLT.md) | 固定: `GLT` | - | - | Simulated Glider Angles and coefficients |
| [GMB1](./GMB1.md) | 固定: `GMB1` | - | - | Solo Gimbal measurements |
| [GMB2](./GMB2.md) | 固定: `GMB2` | - | - | Solo Gimbal estimation and demands |
| [GPA](./GPA.md) | **可拆**: `GPA0`, `GPA1`, ... | `I` | `04_sensors_gps_mag` | GPS accuracy information |
| [GPS](./GPS.md) | **可拆**: `GPS0`, `GPS1`, ... | `I` | `04_sensors_gps_mag` | Information received from GNSS systems attached to the autopilot |
| [GPYW](./GPYW.md) | **可拆**: `GPYW0`, `GPYW1`, ... | `Id` | `04_sensors_gps_mag` | GPS Yaw |
| [GRAW](./GRAW.md) | 固定: `GRAW` | - | `04_sensors_gps_mag` | Raw uBlox data |
| [GRXH](./GRXH.md) | 固定: `GRXH` | - | `04_sensors_gps_mag` | Raw uBlox data - header |
| [GRXS](./GRXS.md) | 固定: `GRXS` | - | `04_sensors_gps_mag` | Raw uBlox data - space-vehicle data |
| [GSLH](./GSLH.md) | 固定: `GSLH` | - | - | GSOF70 LLH with MSL Altitude |
| [GSN1](./GSN1.md) | 固定: `GSN1` | - | - | GSOF49 Full INS Navigation Solution 1 |
| [GSN2](./GSN2.md) | 固定: `GSN2` | - | - | GSOF49 Full INS Navigation Solution 2 |
| [GSPT](./GSPT.md) | 固定: `GSPT` | - | - | GSOF1 GPS Position Time Metadata |
| [GSR1](./GSR1.md) | 固定: `GSR1` | - | - | GSOF50 INS Solution RMS Values 1 |
| [GUIA](./GUIA.md) | **可拆**: `GUIA0`, `GUIA1`, ... | `Type` | `05_attitude_rate_pid` | Guided mode attitude target information |
| [GUIP](./GUIP.md) | **可拆**: `GUIP0`, `GUIP1`, ... | `Type` | `05_attitude_rate_pid` | Guided mode position target information |
| [GYR](./GYR.md) | **可拆**: `GYR0`, `GYR1`, ... | `I` | `02_imu_vibe_fft` | IMU gyroscope data |
| [HEAT](./HEAT.md) | 固定: `HEAT` | - | `01_events_err_mode` | IMU Heater data |
| [HRSC](./HRSC.md) | **可拆**: `HRSC0`, `HRSC1`, ... | `I` | - | Helicopter related messages |
| [HYGR](./HYGR.md) | **可拆**: `HYGR0`, `HYGR1`, ... | `Id` | `04_sensors_gps_mag` | Hygrometer data |
| [ICMB](./ICMB.md) | 固定: `ICMB` | - | - | ICM20789 diagnostics |
| [IE24](./IE24.md) | 固定: `IE24` | - | - | Intelligent Energy Fuel Cell generator (legacy protocol) |
| [IEFC](./IEFC.md) | 固定: `IEFC` | - | - | Intelligent Energy Fuel Cell generator |
| [ILB1](./ILB1.md) | 固定: `ILB1` | - | - | InertialLabs AHRS data1 |
| [ILB2](./ILB2.md) | 固定: `ILB2` | - | - | InertialLabs AHRS data2 |
| [ILB3](./ILB3.md) | 固定: `ILB3` | - | - | InertialLabs AHRS data3 |
| [ILB4](./ILB4.md) | 固定: `ILB4` | - | - | InertialLabs AHRS data4 |
| [ILB5](./ILB5.md) | 固定: `ILB5` | - | - | InertialLabs AHRS data5 |
| [ILB6](./ILB6.md) | 固定: `ILB6` | - | - | InertialLabs AHRS data6 |
| [ILB7](./ILB7.md) | 固定: `ILB7` | - | - | InertialLabs AHRS data7 |
| [ILB8](./ILB8.md) | 固定: `ILB8` | - | - | InertialLabs AHRS data8 |
| [IMU](./IMU.md) | **可拆**: `IMU0`, `IMU1`, ... | `I` | `02_imu_vibe_fft` | Inertial Measurement Unit data |
| [IOMC](./IOMC.md) | 固定: `IOMC` | - | - | IOMCU diagnostic information |
| [IREG](./IREG.md) | 固定: `IREG` | - | - | IMU Register unexpected value change |
| [ISBD](./ISBD.md) | 固定: `ISBD` | - | `02_imu_vibe_fft` | InertialSensor Batch Logging Data |
| [ISBH](./ISBH.md) | 固定: `ISBH` | - | `02_imu_vibe_fft` | InertialSensor Batch Logging Header |
| [JSN1](./JSN1.md) | 固定: `JSN1` | - | - | Log data received from JSON simulator |
| [JSN2](./JSN2.md) | 固定: `JSN2` | - | - | Log data received from JSON simulator |
| [L1C](./L1C.md) | 固定: `L1C` | - | `05_attitude_rate_pid` | L1 adaptive augmentation per axis data |
| [L1F](./L1F.md) | 固定: `L1F` | - | `05_attitude_rate_pid` | L1 fast per-cycle data, written at full loop rate when CC3_LOGFAST is enabled |
| [LAND](./LAND.md) | 固定: `LAND` | - | `07_mission_fence_land` | Slope Landing data |
| [LDET](./LDET.md) | 固定: `LDET` | - | `01_events_err_mode`, `07_mission_fence_land` | Land Detector State |
| [LGR](./LGR.md) | 固定: `LGR` | - | `07_mission_fence_land` | Landing gear information |
| [LOEC](./LOEC.md) | 固定: `LOEC` | - | - | Gathered Loweheiser EFI/Governor telemetry |
| [LOEG](./LOEG.md) | **可拆**: `LOEG0`, `LOEG1`, ... | `I` | - | Gathered Loweheiser EFI/Governor telemetry |
| [MAG](./MAG.md) | **可拆**: `MAG0`, `MAG1`, ... | `I` | `04_sensors_gps_mag` | Information received from compasses |
| [MAGH](./MAGH.md) | 固定: `MAGH` | - | `04_sensors_gps_mag` | Magnetometer high resolution data |
| [MAV](./MAV.md) | 固定: `MAV` | - | `01_events_err_mode` | GCS MAVLink link statistics |
| [MAVC](./MAVC.md) | 固定: `MAVC` | - | `01_events_err_mode` | MAVLink command we have just executed |
| [MCU](./MCU.md) | 固定: `MCU` | - | `01_events_err_mode`, `06_power_rc_esc_can` | MCU voltage and temprature monitering |
| [MISE](./MISE.md) | 固定: `MISE` | - | `07_mission_fence_land` | Executed mission command information; emitted when we start to run an item |
| [MMO](./MMO.md) | 固定: `MMO` | - | - | MMC3416 compass data |
| [MNT](./MNT.md) | **可拆**: `MNT0`, `MNT1`, ... | `I` | `07_mission_fence_land` | Mount's desired and actual roll, pitch and yaw angles |
| [MODE](./MODE.md) | 固定: `MODE` | - | `01_events_err_mode` | vehicle control mode information |
| [MON](./MON.md) | 固定: `MON` | - | `01_events_err_mode` | Main loop performance monitoring message. |
| [MOTB](./MOTB.md) | 固定: `MOTB` | - | `05_attitude_rate_pid` | Motor mixer information |
| [MPCE](./MPCE.md) | 固定: `MPCE` | - | `05_attitude_rate_pid` | MPC east-axis outer-loop debug quantities, SI units |
| [MPCN](./MPCN.md) | 固定: `MPCN` | - | `05_attitude_rate_pid` | MPC north-axis outer-loop debug quantities, SI units |
| [MPCZ](./MPCZ.md) | 固定: `MPCZ` | - | `05_attitude_rate_pid` | MPC vertical (D) outer-loop debug quantities, SI units |
| [MSG](./MSG.md) | 固定: `MSG` | - | `01_events_err_mode` | Textual messages |
| [MULT](./MULT.md) | 固定: `MULT` | - | `01_events_err_mode` | Message mapping from single character to numeric multiplier |
| [NKF0](./NKF0.md) | **可拆**: `NKF00`, `NKF01`, ... | `C` | `03_ekf_nav` | EKF2 beacon sensor diagnostics |
| [NKF1](./NKF1.md) | **可拆**: `NKF10`, `NKF11`, ... | `C` | `03_ekf_nav` | EKF2 estimator outputs |
| [NKF2](./NKF2.md) | **可拆**: `NKF20`, `NKF21`, ... | `C` | `03_ekf_nav` | EKF2 estimator secondary outputs |
| [NKF3](./NKF3.md) | **可拆**: `NKF30`, `NKF31`, ... | `C` | `03_ekf_nav` | EKF2 innovations |
| [NKF4](./NKF4.md) | **可拆**: `NKF40`, `NKF41`, ... | `C` | `03_ekf_nav` | EKF2 variances  SV, SP, SH and SM are probably best described as 'Squared Innovation Test Ratios' where values <1 tells us the measurement was accepted and >1 tells us it was rejected. They represent the square of the (innovation / maximum allowed innovation) where the innovation is the difference between predicted and measured value and the maximum allowed innovation is determined from the uncertainty of the measurement, uncertainty of the prediction and scaled using the number of standard deviations set by the innovation gate parameter for that measurement, eg EK2_MAG_I_GATE, EK2_HGT_I_GATE, etc |
| [NKF5](./NKF5.md) | **可拆**: `NKF50`, `NKF51`, ... | `C` | `03_ekf_nav` | EKF2 Sensor innovations (primary core) and general dumping ground |
| [NKQ](./NKQ.md) | **可拆**: `NKQ0`, `NKQ1`, ... | `C` | `03_ekf_nav` | EKF2 quaternion defining the rotation from NED to XYZ (autopilot) axes |
| [NKT](./NKT.md) | **可拆**: `NKT0`, `NKT1`, ... | `C` | `03_ekf_nav` | EKF2 timing information |
| [NKY0](./NKY0.md) | **可拆**: `NKY00`, `NKY01`, ... | `C` | `03_ekf_nav` | EKF Yaw Estimator States |
| [NKY1](./NKY1.md) | **可拆**: `NKY10`, `NKY11`, ... | `C` | `03_ekf_nav` | EKF Yaw Estimator Innovations |
| [NPTR](./NPTR.md) | 固定: `NPTR` | - | - | An access to the reserved first 1k of memory was trapped. Almost always a null pointer dereference. |
| [NVF](./NVF.md) | 固定: `NVF` | - | - | Named Value Float messages; messages sent to GCS via NAMED_VALUE_FLOAT |
| [NVI](./NVI.md) | 固定: `NVI` | - | - | Named Value Int messages; messages sent to GCS via NAMED_VALUE_INT |
| [NVS](./NVS.md) | 固定: `NVS` | - | - | Named Value String messages; messages sent to GCS via NAMED_VALUE_STRING |
| [OABR](./OABR.md) | **可拆**: `OABR0`, `OABR1`, ... | `Type` | `07_mission_fence_land` | Object avoidance (Bendy Ruler) diagnostics |
| [OADJ](./OADJ.md) | 固定: `OADJ` | - | `07_mission_fence_land` | Object avoidance (Dijkstra) diagnostics |
| [OAVG](./OAVG.md) | 固定: `OAVG` | - | `07_mission_fence_land` | Object avoidance path planning visgraph points |
| [OF](./OF.md) | 固定: `OF` | - | `04_sensors_gps_mag` | Optical flow sensor data |
| [OFCA](./OFCA.md) | 固定: `OFCA` | - | - | Optical Flow Calibration sample |
| [ORGN](./ORGN.md) | **可拆**: `ORGN0`, `ORGN1`, ... | `Type` | `01_events_err_mode` | Vehicle navigation origin or other notable position |
| [PARM](./PARM.md) | 固定: `PARM` | - | `01_events_err_mode` | parameter value |
| [PIDA](./PIDA.md) | 固定: `PIDA` | - | `05_attitude_rate_pid` | Proportional/Integral/Derivative gain values for vertical acceleration |
| [PIDE](./PIDE.md) | 固定: `PIDE` | - | `05_attitude_rate_pid` | Proportional/Integral/Derivative gain values for East/West velocity |
| [PIDN](./PIDN.md) | 固定: `PIDN` | - | `05_attitude_rate_pid` | Proportional/Integral/Derivative gain values for North/South velocity |
| [PIDP](./PIDP.md) | 固定: `PIDP` | - | `05_attitude_rate_pid` | Proportional/Integral/Derivative gain values for Pitch rate |
| [PIDR](./PIDR.md) | 固定: `PIDR` | - | `05_attitude_rate_pid` | Proportional/Integral/Derivative gain values for Roll rate |
| [PIDS](./PIDS.md) | 固定: `PIDS` | - | `05_attitude_rate_pid` | Proportional/Integral/Derivative gain values for ground steering yaw rate |
| [PIDW](./PIDW.md) | 固定: `PIDW` | - | `05_attitude_rate_pid` | Proportional/Integral/Derivative gain values for wheel rate |
| [PIDY](./PIDY.md) | 固定: `PIDY` | - | `05_attitude_rate_pid` | Proportional/Integral/Derivative gain values for Yaw rate |
| [PL](./PL.md) | 固定: `PL` | - | `07_mission_fence_land` | Precision Landing messages |
| [PM](./PM.md) | 固定: `PM` | - | `01_events_err_mode` | autopilot system performance and general data dumping ground |
| [POS](./POS.md) | 固定: `POS` | - | `03_ekf_nav` | Canonical vehicle position |
| [POWR](./POWR.md) | 固定: `POWR` | - | `01_events_err_mode`, `06_power_rc_esc_can` | System power information |
| [PRTN](./PRTN.md) | 固定: `PRTN` | - | - | Plane Parameter Tuning data |
| [PRX](./PRX.md) | 固定: `PRX` | - | `07_mission_fence_land` | Proximity Filtered sensor data |
| [PRXR](./PRXR.md) | 固定: `PRXR` | - | `07_mission_fence_land` | Proximity Raw sensor data |
| [PSCD](./PSCD.md) | 固定: `PSCD` | - | `05_attitude_rate_pid` | Position Control Down |
| [PSCE](./PSCE.md) | 固定: `PSCE` | - | `05_attitude_rate_pid` | Position Control East |
| [PSCN](./PSCN.md) | 固定: `PSCN` | - | `05_attitude_rate_pid` | Position Control North |
| [PSOD](./PSOD.md) | 固定: `PSOD` | - | `05_attitude_rate_pid` | Position Control Offsets Down |
| [PSOE](./PSOE.md) | 固定: `PSOE` | - | `05_attitude_rate_pid` | Position Control Offsets East |
| [PSON](./PSON.md) | 固定: `PSON` | - | `05_attitude_rate_pid` | Position Control Offsets North |
| [PSOT](./PSOT.md) | 固定: `PSOT` | - | `05_attitude_rate_pid` | Position Control Offsets Terrain (Down) |
| [PTUN](./PTUN.md) | 固定: `PTUN` | - | - | Parameter Tuning information |
| [QWIK](./QWIK.md) | 固定: `QWIK` | - | - | Quicktune |
| [RAD](./RAD.md) | 固定: `RAD` | - | `01_events_err_mode` | Telemetry radio statistics |
| [RALY](./RALY.md) | 固定: `RALY` | - | - | Rally point information |
| [RASH](./RASH.md) | 固定: `RASH` | - | - | Replay Airspeed Sensor Header |
| [RASI](./RASI.md) | 固定: `RASI` | - | - | Replay Airspeed Sensor Instance data |
| [RATE](./RATE.md) | 固定: `RATE` | - | `05_attitude_rate_pid` | Desired and achieved vehicle attitude rates. Not logged in Fixed Wing Plane modes. |
| [RBCH](./RBCH.md) | 固定: `RBCH` | - | - | Replay Data Beacon Header |
| [RBCI](./RBCI.md) | 固定: `RBCI` | - | - | Replay Data Beacon Instance |
| [RBOH](./RBOH.md) | 固定: `RBOH` | - | - | Replay body odometry data |
| [RBRH](./RBRH.md) | 固定: `RBRH` | - | - | Replay Data Barometer Header |
| [RBRI](./RBRI.md) | 固定: `RBRI` | - | - | Replay Data Barometer Instance |
| [RCDA](./RCDA.md) | 固定: `RCDA` | - | `06_power_rc_esc_can` | Raw RC data |
| [RCI2](./RCI2.md) | 固定: `RCI2` | - | `06_power_rc_esc_can` | (More) RC input channels to vehicle |
| [RCIN](./RCIN.md) | 固定: `RCIN` | - | `06_power_rc_esc_can` | RC input channels to vehicle |
| [RCO2](./RCO2.md) | 固定: `RCO2` | - | `06_power_rc_esc_can` | Servo channel output values 15 to 18 |
| [RCO3](./RCO3.md) | 固定: `RCO3` | - | `06_power_rc_esc_can` | Servo channel output values 19 to 32 |
| [RCOU](./RCOU.md) | 固定: `RCOU` | - | `06_power_rc_esc_can` | Servo channel output values 1 to 14 |
| [RELY](./RELY.md) | **可拆**: `RELY0`, `RELY1`, ... | `Instance` | `06_power_rc_esc_can` | Relay state |
| [REPH](./REPH.md) | 固定: `REPH` | - | - | Replay external position data |
| [REV2](./REV2.md) | 固定: `REV2` | - | - | Replay Event (EKF2) |
| [REV3](./REV3.md) | 固定: `REV3` | - | - | Replay Event (EKF3) |
| [REVH](./REVH.md) | 固定: `REVH` | - | - | Replay external velocity data |
| [REY3](./REY3.md) | 固定: `REY3` | - | - | Replay Euler Yaw event |
| [RF](./RF.md) | 固定: `RF` | - | - | RealFlight mode messages |
| [RFND](./RFND.md) | **可拆**: `RFND0`, `RFND1`, ... | `Instance` | `04_sensors_gps_mag` | Rangefinder sensor information |
| [RFRF](./RFRF.md) | 固定: `RFRF` | - | - | Replay FRame data - Finished frame |
| [RFRH](./RFRH.md) | 固定: `RFRH` | - | - | Replay FRame Header |
| [RFRN](./RFRN.md) | 固定: `RFRN` | - | - | Replay FRame - aNother frame header |
| [RGPH](./RGPH.md) | 固定: `RGPH` | - | - | Replay Data GPS Header |
| [RGPI](./RGPI.md) | 固定: `RGPI` | - | - | Replay Data GPS Instance, infrequently changing data |
| [RGPJ](./RGPJ.md) | 固定: `RGPJ` | - | - | Replay Data GPS Instance - rapidly changing data |
| [RGPK](./RGPK.md) | 固定: `RGPK` | - | - | Replay Data GPS Instance - moving baseline yaw antenna offset (low-rate, only logged when changed) |
| [RICH](./RICH.md) | 固定: `RICH` | - | - | Richenpower generator telemetry |
| [RISH](./RISH.md) | 固定: `RISH` | - | - | Replay Inertial Sensor header |
| [RISI](./RISI.md) | 固定: `RISI` | - | - | Replay Inertial Sensor instance data |
| [RISJ](./RISJ.md) | 固定: `RISJ` | - | - | Replay Inertial Sensor instance metadata (low-rate, only logged when changed) |
| [RMGH](./RMGH.md) | 固定: `RMGH` | - | - | Replay Data Magnetometer Header |
| [RMGI](./RMGI.md) | 固定: `RMGI` | - | - | Replay Data Magnetometer Instance |
| [ROFH](./ROFH.md) | 固定: `ROFH` | - | - | Replay optical flow data |
| [RPM](./RPM.md) | **可拆**: `RPM0`, `RPM1`, ... | `I` | `04_sensors_gps_mag` | Data from RPM sensors |
| [RRNH](./RRNH.md) | 固定: `RRNH` | - | - | Replay Data Rangefinder Header |
| [RRNI](./RRNI.md) | 固定: `RRNI` | - | - | Replay Data Rangefinder Instance |
| [RSLL](./RSLL.md) | 固定: `RSLL` | - | - | Replay Set Lat Lng event |
| [RSO2](./RSO2.md) | 固定: `RSO2` | - | - | Replay Set Origin event (EKF2) |
| [RSO3](./RSO3.md) | 固定: `RSO3` | - | - | Replay Set Origin event (EKF3) |
| [RSSI](./RSSI.md) | 固定: `RSSI` | - | `06_power_rc_esc_can` | Received Signal Strength Indicator for RC receiver |
| [RTC](./RTC.md) | 固定: `RTC` | - | - | RTC (Unix time) information |
| [RTCM](./RTCM.md) | 固定: `RTCM` | - | - | GPS atmospheric perturbation data |
| [RTDT](./RTDT.md) | 固定: `RTDT` | - | `05_attitude_rate_pid` | Attitude controller time deltas |
| [RTER](./RTER.md) | 固定: `RTER` | - | - | Replay Terrain SRTM Altitude |
| [RVOH](./RVOH.md) | 固定: `RVOH` | - | - | Replay Data Visual Odometry data |
| [RWA2](./RWA2.md) | 固定: `RWA2` | - | - | Replay set-default-airspeed event (EKF2) |
| [RWA3](./RWA3.md) | 固定: `RWA3` | - | - | Replay set-default-airspeed event (EKF3) |
| [RWOH](./RWOH.md) | 固定: `RWOH` | - | - | Replay wheel odometry data |
| [SA](./SA.md) | 固定: `SA` | - | `07_mission_fence_land` | Simple Avoidance messages |
| [SAF1](./SAF1.md) | 固定: `SAF1` | - | - | Simulated Blimp Sin-Angles |
| [SAN1](./SAN1.md) | 固定: `SAN1` | - | - | Simulated Blimp Angles |
| [SAN2](./SAN2.md) | 固定: `SAN2` | - | - | Simulated Blimp Angles |
| [SBA1](./SBA1.md) | 固定: `SBA1` | - | - | Simulated Blimp Body-Frame accelerations |
| [SBPH](./SBPH.md) | 固定: `SBPH` | - | - | Swift Health Data |
| [SBRE](./SBRE.md) | 固定: `SBRE` | - | - | Swift Time Data |
| [SCR](./SCR.md) | 固定: `SCR` | - | - | Scripting runtime stats |
| [SCTL](./SCTL.md) | 固定: `SCTL` | - | - | Simulated Glider Drop control outputs |
| [SCVE](./SCVE.md) | 固定: `SCVE` | - | - | Debug message for SCurve internal error |
| [SFA1](./SFA1.md) | 固定: `SFA1` | - | - | Simulated Blimp Fin Angles |
| [SFAN](./SFAN.md) | 固定: `SFAN` | - | - | Simulated Blimp Servo Angles |
| [SFN](./SFN.md) | 固定: `SFN` | - | - | Simulated Blimp Fin Forces |
| [SFT](./SFT.md) | 固定: `SFT` | - | - | Simulated Blimp Fin Thrust |
| [SFV1](./SFV1.md) | 固定: `SFV1` | - | - | Simulated Blimp Fin Velocities |
| [SIDD](./SIDD.md) | 固定: `SIDD` | - | `05_attitude_rate_pid` | System ID data |
| [SIDS](./SIDS.md) | 固定: `SIDS` | - | `05_attitude_rate_pid` | System ID settings |
| [SIM](./SIM.md) | 固定: `SIM` | - | - | SITL simulator state |
| [SIM2](./SIM2.md) | 固定: `SIM2` | - | - | Additional simulator state |
| [SITL](./SITL.md) | 固定: `SITL` | - | - | Simulation data |
| [SL2](./SL2.md) | 固定: `SL2` | - | - | More Simulated Glider Dropped Calculations |
| [SLD](./SLD.md) | 固定: `SLD` | - | - | Simulated Glider Dropped Calculations |
| [SLUP](./SLUP.md) | 固定: `SLUP` | - | - | Slung payload |
| [SLV1](./SLV1.md) | **可拆**: `SLV10`, `SLV11`, ... | `Instance` | - | Log data received from JSON simulator 1 |
| [SLV2](./SLV2.md) | **可拆**: `SLV20`, `SLV21`, ... | `Instance` | - | Log data received from JSON simulator 2 |
| [SMGC](./SMGC.md) | 固定: `SMGC` | - | - | Simulated Blimp Mass and COG |
| [SMOO](./SMOO.md) | 固定: `SMOO` | - | - | Smoothed sensor data fed to EKF to avoid inconsistencies |
| [SMVZ](./SMVZ.md) | **可拆**: `SMVZ0`, `SMVZ1`, ... | `Id` | - | Simulated Volz servo information |
| [SPOL](./SPOL.md) | 固定: `SPOL` | - | - | Spool state logging |
| [SRT1](./SRT1.md) | 固定: `SRT1` | - | - | Simulated Blimp Rotational forces |
| [SRT2](./SRT2.md) | 固定: `SRT2` | - | - | Transformed Simulated Blimp Rotational forces |
| [SRT3](./SRT3.md) | 固定: `SRT3` | - | - | Simulated Blimp Torques |
| [SRTL](./SRTL.md) | 固定: `SRTL` | - | `05_attitude_rate_pid` | SmartRTL statistics |
| [SSAN](./SSAN.md) | 固定: `SSAN` | - | - | Simulated Blimp Servo Inputs |
| [STAK](./STAK.md) | **可拆**: `STAK0`, `STAK1`, ... | `Id` | - | Stack information |
| [SURF](./SURF.md) | **可拆**: `SURF0`, `SURF1`, ... | `I` | `04_sensors_gps_mag` | Surface distance measurement |
| [SWSH](./SWSH.md) | **可拆**: `SWSH0`, `SWSH1`, ... | `I` | - | Helicopter swashplate logging |
| [TCLR](./TCLR.md) | **可拆**: `TCLR0`, `TCLR1`, ... | `I` | - | Temperature Calibration Information |
| [TEMP](./TEMP.md) | **可拆**: `TEMP0`, `TEMP1`, ... | `Instance` | `04_sensors_gps_mag` | Temperature Sensor Data |
| [TERR](./TERR.md) | 固定: `TERR` | - | `03_ekf_nav` | Terrain database information |
| [TETH](./TETH.md) | 固定: `TETH` | - | - | Tether state |
| [THRO](./THRO.md) | 固定: `THRO` | - | - | Throw Mode messages |
| [THST](./THST.md) | 固定: `THST` | - | - | Maximum thrust limitation based on battery voltage in Toy Mode |
| [TRIG](./TRIG.md) | **可拆**: `TRIG0`, `TRIG1`, ... | `I` | `07_mission_fence_land` | Camera shutter information |
| [TRMP](./TRMP.md) | **可拆**: `TRMP0`, `TRMP1`, ... | `I` | - | Torqeedo Motor Param |
| [TRMS](./TRMS.md) | **可拆**: `TRMS0`, `TRMS1`, ... | `I` | - | Torqeedo Motor Status |
| [TRQD](./TRQD.md) | **可拆**: `TRQD0`, `TRQD1`, ... | `I` | - | Torqeedo Status |
| [TRSE](./TRSE.md) | **可拆**: `TRSE0`, `TRSE1`, ... | `I` | - | Torqeedo System Setup |
| [TRST](./TRST.md) | **可拆**: `TRST0`, `TRST1`, ... | `I` | - | Torqeedo System State |
| [TSYN](./TSYN.md) | 固定: `TSYN` | - | - | Time synchronisation response information |
| [UART](./UART.md) | **可拆**: `UART0`, `UART1`, ... | `I` | - | UART stats |
| [UBX1](./UBX1.md) | **可拆**: `UBX10`, `UBX11`, ... | `Instance` | `04_sensors_gps_mag` | uBlox-specific GPS information (part 1) |
| [UBX2](./UBX2.md) | **可拆**: `UBX20`, `UBX21`, ... | `Instance` | `04_sensors_gps_mag` | uBlox-specific GPS information (part 2) |
| [UBXT](./UBXT.md) | **可拆**: `UBXT0`, `UBXT1`, ... | `I` | `04_sensors_gps_mag` | uBlox specific UBX-TIM-TM2 logging, see uBlox interface description |
| [UNIT](./UNIT.md) | 固定: `UNIT` | - | `01_events_err_mode` | Message mapping from single character to SI unit |
| [VER](./VER.md) | 固定: `VER` | - | `01_events_err_mode` | Ardupilot version |
| [VIBE](./VIBE.md) | **可拆**: `VIBE0`, `VIBE1`, ... | `IMU` | `02_imu_vibe_fft` | Processed (acceleration) vibration information |
| [VISO](./VISO.md) | 固定: `VISO` | - | `03_ekf_nav` | Visual Odometry |
| [VISP](./VISP.md) | 固定: `VISP` | - | `03_ekf_nav` | Vision Position |
| [VISV](./VISV.md) | 固定: `VISV` | - | `03_ekf_nav` | Vision Velocity |
| [VNAT](./VNAT.md) | 固定: `VNAT` | - | - | VectorNav Attitude data |
| [VNIM](./VNIM.md) | 固定: `VNIM` | - | - | VectorNav IMU data |
| [VNKF](./VNKF.md) | 固定: `VNKF` | - | - | VectorNav INS Kalman Filter data |
| [VSTB](./VSTB.md) | 固定: `VSTB` | - | - | Log message for video stabilisation software such as Gyroflow |
| [WDOG](./WDOG.md) | 固定: `WDOG` | - | `01_events_err_mode` | Watchdog diagnostics |
| [WENC](./WENC.md) | 固定: `WENC` | - | - | Wheel encoder measurements |
| [WINC](./WINC.md) | 固定: `WINC` | - | `07_mission_fence_land` | Winch |
| [WIND](./WIND.md) | 固定: `WIND` | - | - | Windvane readings |
| [XKF0](./XKF0.md) | **可拆**: `XKF00`, `XKF01`, ... | `C` | `03_ekf_nav` | EKF3 beacon sensor diagnostics |
| [XKF1](./XKF1.md) | **可拆**: `XKF10`, `XKF11`, ... | `C` | `03_ekf_nav` | EKF3 estimator outputs |
| [XKF2](./XKF2.md) | **可拆**: `XKF20`, `XKF21`, ... | `C` | `03_ekf_nav` | EKF3 estimator secondary outputs |
| [XKF3](./XKF3.md) | **可拆**: `XKF30`, `XKF31`, ... | `C` | `03_ekf_nav` | EKF3 innovations |
| [XKF4](./XKF4.md) | **可拆**: `XKF40`, `XKF41`, ... | `C` | `03_ekf_nav` | EKF3 variances.  SV, SP, SH and SM are probably best described as 'Squared Innovation Test Ratios' where values <1 tells us the measurement was accepted and >1 tells us it was rejected. They represent the square of the (innovation / maximum allowed innovation) where the innovation is the difference between predicted and measured value and the maximum allowed innovation is determined from the uncertainty of the measurement, uncertainty of the prediction and scaled using the number of standard deviations set by the innovation gate parameter for that measurement, eg EK3_MAG_I_GATE, EK3_HGT_I_GATE, etc |
| [XKF5](./XKF5.md) | **可拆**: `XKF50`, `XKF51`, ... | `C` | `03_ekf_nav` | EKF3 Sensor innovations (primary core) and general dumping ground |
| [XKFA](./XKFA.md) | **可拆**: `XKFA0`, `XKFA1`, ... | `C` | `03_ekf_nav` | EKF3 AGL Kalman Filter state (optionally used in Optical Flow scaling) |
| [XKFD](./XKFD.md) | **可拆**: `XKFD0`, `XKFD1`, ... | `C` | `03_ekf_nav` | EKF3 Body Frame Odometry errors |
| [XKFM](./XKFM.md) | **可拆**: `XKFM0`, `XKFM1`, ... | `C` | `03_ekf_nav` | EKF3 diagnostic data for on-ground-and-not-moving check |
| [XKFS](./XKFS.md) | **可拆**: `XKFS0`, `XKFS1`, ... | `C` | `03_ekf_nav` | EKF3 sensor selection |
| [XKQ](./XKQ.md) | **可拆**: `XKQ0`, `XKQ1`, ... | `C` | `03_ekf_nav` | EKF3 quaternion defining the rotation from NED to XYZ (autopilot) axes |
| [XKT](./XKT.md) | **可拆**: `XKT0`, `XKT1`, ... | `C` | `03_ekf_nav` | EKF3 timing information |
| [XKTV](./XKTV.md) | **可拆**: `XKTV0`, `XKTV1`, ... | `C` | `03_ekf_nav` | EKF3 Yaw Estimator States |
| [XKV1](./XKV1.md) | **可拆**: `XKV10`, `XKV11`, ... | `C` | `03_ekf_nav` | EKF3 State variances (primary core) |
| [XKV2](./XKV2.md) | **可拆**: `XKV20`, `XKV21`, ... | `C` | `03_ekf_nav` | more EKF3 State Variances (primary core) |
| [XKY0](./XKY0.md) | **可拆**: `XKY00`, `XKY01`, ... | `C` | `03_ekf_nav` | EKF Yaw Estimator States |
| [XKY1](./XKY1.md) | **可拆**: `XKY10`, `XKY11`, ... | `C` | `03_ekf_nav` | EKF Yaw Estimator Innovations |
