#include<stdio.h>
#include "Keypad.hpp"
#include <pcf8574.h>
#include <lcd.h>


#include <wiringPi.h>
#include <wiringPiI2C.h>

const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {  //key code
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {16, 20, 21, 26}; //define the row pins for the keypad
byte colPins[COLS] = {19, 13, 6, 5};   //define the column pins for the keypad
//create Keypad object
Keypad keypad = Keypad( makeKeymap(keys), rowPins, colPins, ROWS, COLS );

int pcf8574_address = 0x27;        // PCF8574T:0x27, PCF8574AT:0x3F
#define BASE 64         // BASE any number above 64
//Define the output pins of the PCF8574, which are directly connected to the LCD1602 pin.
#define RS      BASE+0
#define RW      BASE+1
#define EN      BASE+2
#define LED     BASE+3
#define D4      BASE+4
#define D5      BASE+5
#define D6      BASE+6
#define D7      BASE+7

int lcdhd;

int detectI2C(int addr){
    int _fd = wiringPiI2CSetup (addr);   
    if (_fd < 0){		
        printf("Error address : 0x%x \n",addr);
        return 0 ;
    } 
    else{	
        if(wiringPiI2CWrite(_fd,0) < 0){
            printf("Not found device in address 0x%x \n",addr);
            return 0;
        }
        else{
            printf("Found device in address 0x%x \n",addr);
            return 1 ;
        }
    }
}

int main() {
	int i;

	printf("Program is starting ...\n");

	wiringPiSetup();  
	if(detectI2C(0x27)){
		pcf8574_address = 0x27;
	}else if(detectI2C(0x3F)){
		pcf8574_address = 0x3F;
	}else{
		printf("No correct I2C address found, \n"
		"Please use command 'i2cdetect -y 1' to check the I2C address! \n"
		"Program Exit. \n");
		return -1;
	}
	pcf8574Setup(BASE,pcf8574_address);//initialize PCF8574
	for(i=0;i<8;i++){
		pinMode(BASE+i,OUTPUT);     //set PCF8574 port to output mode
	} 
	digitalWrite(LED,HIGH);     //turn on LCD backlight
	digitalWrite(RW,LOW);       //allow writing to LCD
	lcdhd = lcdInit(2,16,4,RS,EN,D4,D5,D6,D7,0,0,0,0);// initialize LCD and return “handle” used to handle LCD
	if(lcdhd == -1){
		printf("lcdInit failed !");
		return 1;
	}
	 
	
	int a_o, b_o, a, b, res = 0;

	wiringPiSetupGpio();//Initialize wiringPi. Use BCM Number.
    
	int state = 0;
	char key = 0;
	char op = ' ';
	keypad.setDebounceTime(50);
	while(1){
		key = keypad.getKey();  //get the state of keys
		if (key){       //if a key is pressed, print out its key code
			printf("You Pressed key :  %c \n",key);
			if (state == 0) {
				a_o = (key - '0');	
				state++;
				
				lcdPosition(lcdhd,0,0);     // set the LCD cursor position to (0,0) 
				lcdPrintf(lcdhd,"%d",a_o);// Display CPU temperature on LCD

			} else if (state == 1) {
				switch (key) {
					case 'A':
						op = '+';
						break;
					case 'B':
						op = '-';
						break;
					case 'C':
						op = '*';
						break;
					case 'D':
						op = '/';
						break;
					case '#':
						op = '!';
						break;
				}	
				state = 2;
				lcdPosition(lcdhd,2,0);     // set the LCD cursor position to (0,0) 
				lcdPrintf(lcdhd,"%c",op);// Display CPU temperature on LCD
				if (op == '!') break;
			} else if (state == 2){
				b_o = key - '0';
				state = 3;
				lcdPosition(lcdhd,4,0);     // set the LCD cursor position to (0,0) 
				lcdPrintf(lcdhd,"%d",b_o);// Display CPU temperature on LCD
				break;
			}
		}
	}
	 
	a = a_o;
	b = b_o;
	switch(op) {
		case '+':
			res = a + b;
			break;
		case '-':
			res = a - b;
			break;
		case '*':
			res = a * b;
			break;
		case '/':
			res = a / b;
			break;
		case '!':
			res = a;
			while (a > 2)
				res *= --a;
			break;
		default:
			printf("Error, operação não reconhecida");
			return 0;
	}
	res &= 0xF;
	if (res & 0x8) 
		res |= -16;

	
	lcdPosition(lcdhd,0,1);     // set the LCD cursor position to (0,0) 
	lcdPrintf(lcdhd,"Res:%d",res);// Display CPU temperature on LCD

	printf("Resultado: %d\n", res);

}
