typedef unsigned int u32;
typedef 	signed int s32;
typedef unsigned char u8;
typedef 	signed char s8;
typedef unsigned short int u16;
typedef   signed short int s16;

typedef struct CAN1_MSG{
	u32 id;		         // identifier
	u32 byteA;			 // data 1
	u32 byteB;			 // data 2
	u8 rtr;				 // data or remote frame
	u8 dlc;				 // number of bits data should be sent 
	u8 ff;				 //	frame is standard or extended
}CAN1;


extern void delay_ms(unsigned int);
extern void delay_sec(unsigned int);


// uart functions
extern void uart0_init(unsigned int);
extern void uart0_tx(unsigned char);
extern void uart0_tx_string(char *);

// i2c functions
void i2c_init (void);
void i2c_send(unsigned char , unsigned char, unsigned char);
char i2c_receive(unsigned char , unsigned char );



// lcd functions
void lcd_cmd(unsigned char);
void lcd_init(void);
void lcd_string(char *);
void lcd_data(unsigned char);
char * itoa(int );


// main functions
void read_rtc(void);
void read_ext_adc(void);
void read_onchip_sensors(void);
void can_send( int, int);


// spi functions
void spi0_init(void);
unsigned char spi0(unsigned char);
unsigned int mcp3204_adc_read(unsigned char);

// on chip adc functions
void adc_init(void);
unsigned int  adc_read(unsigned char);

// CAN driver functions
void can1_init(void);
//void config_vic_for_can1(void);
void can1_rx(CAN1 *ptr);
void can1_tx(CAN1 v);
