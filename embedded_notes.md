# STM32 Practicum Notes

## Hardware Timers

Current Hardware:

	Microcontroller - STM32F407-DISC1
		- Running the embedded software
	Motor - Pololu 37D 12V 100:1 gearmotor
		- Converts electrical power to rotational movement
	Motor Driver - Cytron MD10C Rev 3.0
		- Delivers controlled electrical power to the motor
	Power Supply - 12V 10A DC adapter
		- Powers the motor driver and motor
	Encoder - integrated with the motor
		- Measures the motor rotation
	Debugger - Onbard ST-LINK
		- Programs and debugs STM32F407
	Multimeter
		- Measures voltate and checks electrical connections

GPIO (General Purpose Input/Output Pins)
	- These pins alone can't power motor
	- STM32 sends lower power control signals to the motor driver
	(Cytron MD10C)
	-Motor driver uses singals to control power delivered from 12V 
	power supply 

.ioc file - usually setup through UI in STM32CubeMX
contains project configuration info such as:
	- Microcontroller selection
	- Pin assignments
	- GPIO modes
	- Timer configurations
	- Clock settings
	- Peripheral configuration

.h file - header file, you put all headings and declarations

stm32f4xx_hal_tim.h: Contains HAL timer declarations and types.

syscalls.c - Can be used to connect printf and debugging output

Structures(struct)
ex.
	typedef struct
	{
	    int rpm;
	    float voltage;
	    int direction;
	} Motor;
	
Motor motor1;
motor1.rpm = 100;
motor1.voltage = 12.0f;

In c must contain a function declaration at the top of the file, 
and the defintion in the lower down.

typedef - creates an alternative name for a types

	ex.
	typedef struct
	{
		int rpm;
	}	Motor;
	
STM32 HAL Library 
HAL = Hardware Abstraction Library
- Provided by STMicroelectronics, HAl functions allow to interact with
microcontroller peripherals without manually manipulating every
hardware register,

	ex.
	
	HAL_Init();
	
	//htim4 = variable for the hardware timer
	//This function uses handle to determine which timer to handle on
	HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1); 
	
	
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_13, GPIO_PIN_SET);
	
	HAL_GPIO_ReadPin(B1_GPIO_Port, B1_Pin);
	
	HAL_Delay(3000);

Timebase provides a regular timing reference that STM32's HAL library uses to keep track of elapsed time.
	options: Systick (default)




