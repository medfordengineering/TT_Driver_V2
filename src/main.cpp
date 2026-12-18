

/*//C:\Users\student\Documents\GitHub\TT_Driver_V1\.pio\libdeps\bluepill_f103c8\Simple FOC\src\drivers\hardware_specific\stm32
// Modify line 128*/


#include <SimpleFOC.h>

// BLDCMotor(pole pair number);
BLDCMotor motor = BLDCMotor(11); //GBM4108
BLDCDriver3PWM driver = BLDCDriver3PWM(PB6, PB7, PB8, PB9);
Encoder encoder = Encoder(PB13, PB12, 4); // Encoder(pinA, pinB, counts_per_rev)

// channel A and B callbacks
void doA(){encoder.handleA();}
void doB(){encoder.handleB();}

// instantiate the commander
Commander command = Commander(Serial);
void doMotor(char* cmd) { command.motor(&motor, cmd); }

//void doTarget(char* cmd) { command.scalar(&motor.target, cmd); }
//void doLimit(char* cmd) { command.scalar(&motor.voltage_limit, cmd); }

void setup() {

  Serial.begin(115200);
  SimpleFOCDebug::enable(&Serial);  //Verbose debugging

  encoder.init();
  encoder.enableInterrupts(doA, doB); 
  motor.linkSensor(&encoder);

  driver.voltage_limit = 12; 
  if(!driver.init()){
    Serial.println("Driver init failed!");
    return;
  }
  motor.linkDriver(&driver);

  // aligning voltage
  motor.voltage_sensor_align = 5;

  
  motor.voltage_limit = 12; //set your voltage limit in volts;   // [V]
 
  // set motion control loop to be used
  motor.torque_controller = TorqueControlType::voltage;
  motor.controller = MotionControlType::torque;

// comment out if not needed
  motor.useMonitoring(Serial);

  // init motor hardware
  if(!motor.init()){
    Serial.println("Motor init failed!");
    return;
  }

// align sensor and start FOC
  if(!motor.initFOC()){
    Serial.println("FOC init failed!");
    return;
  }

// set the initial motor target
  motor.target = 2; // Volts 

  // add target command M
  command.add('M', doMotor, "Motor");

  Serial.println(F("Motor ready."));
  Serial.println(F("Set the target using serial terminal and command M:"));
  _delay(1000);
}

void loop() {

  // loop FOC algorithm, should be called as 
  // frequently as possible for best 
  // performance (e.g. 1kHz+)
  motor.loopFOC();

  // open loop velocity movement
  motor.move();

  // user communication
  command.run();
}