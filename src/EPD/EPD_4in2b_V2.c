/*****************************************************************************
* | File      	:   EPD_4in2b_V2.c
* | Author      :   Waveshare team
* | Function    :   4.2inch e-paper b V2
* | Info        :
*----------------
* |	This version:   V1.0
* | Date        :   2020-11-27
* | Info        :
#
# Permission is hereby granted, free of charge, to any person obtaining a copy
# of this software and associated documnetation files (the "Software"), to deal
# in the Software without restriction, including without limitation the rights
# to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
# copies of the Software, and to permit persons to  whom the Software is
# furished to do so, subject to the following conditions:
#
# The above copyright notice and this permission notice shall be included in
# all copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
# IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
# FITNESS OR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
# AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
# LIABILITY WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
# OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
# THE SOFTWARE.
#
******************************************************************************/
#include "EPD_4in2b_V2.h"

const unsigned char EPD_4IN2B_V2_lut_full_update[] = {
    0x22, 0x55, 0xAA, 0x55, 0xAA, 0x55, 0xAA, 0x11,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x1E, 0x1E, 0x1E, 0x1E, 0x1E, 0x1E, 0x1E, 0x1E,
    0x01, 0x00, 0x00, 0x00, 0x00, 0x00
};

const unsigned char EPD_4IN2B_V2_lut_partial_update[] = {
    0x18, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x0F, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

unsigned char gImage_2in13[128 / 8 * EPD_4IN2B_V2_HEIGHT];
static void EPD_4IN2B_V2_SetWindows(int x_start, int y_start, int x_end, int y_end);
/******************************************************************************
function :	Software reset
parameter:
******************************************************************************/
static void EPD_4IN2B_V2_Reset(void)
{
    DEV_Digital_Write(EPD_RST_PIN, 1);
    DEV_Delay_ms(200);
    DEV_Digital_Write(EPD_RST_PIN, 0);
    DEV_Delay_ms(2);
    DEV_Digital_Write(EPD_RST_PIN, 1);
    DEV_Delay_ms(200);
}

/******************************************************************************
function :	send command
parameter:
     Reg : Command register
******************************************************************************/
void EPD_4IN2B_V2_SendCommand(UBYTE Reg)
{
    DEV_Digital_Write(EPD_DC_PIN, 0);
    DEV_Digital_Write(EPD_CS_PIN, 0);
    DEV_SPI_WriteByte(Reg);
    DEV_Digital_Write(EPD_CS_PIN, 1);
}

/******************************************************************************
function :	send data
parameter:
    Data : Write data
******************************************************************************/
void EPD_4IN2B_V2_SendData(UBYTE Data)
{
    DEV_Digital_Write(EPD_DC_PIN, 1);
    DEV_Digital_Write(EPD_CS_PIN, 0);
    DEV_SPI_WriteByte(Data);
    DEV_Digital_Write(EPD_CS_PIN, 1);
}

int buffer_cpy_cnt=0;
void EPD_4IN2B_V2_SendData2(UBYTE *Data, UBYTE Len)
{
    UBYTE i;
    for(i=0;i<Len;i++)
    {
        gImage_2in13[buffer_cpy_cnt+i]=*(Data++);
    }
    buffer_cpy_cnt+=Len;
}

static void EPD_4IN2B_V2_SetWindows(int x_start, int y_start, int x_end, int y_end)
{
    EPD_4IN2B_V2_SendCommand(0x44);
    /* x point must be the multiple of 8 or the last 3 bits will be ignored */
    EPD_4IN2B_V2_SendData((x_start >> 3) & 0xFF);
    EPD_4IN2B_V2_SendData((x_end >> 3) & 0xFF);
    EPD_4IN2B_V2_SendCommand(0x45);
    EPD_4IN2B_V2_SendData(y_start & 0xFF);
    EPD_4IN2B_V2_SendData((y_start >> 8) & 0xFF);
    EPD_4IN2B_V2_SendData(y_end & 0xFF);
    EPD_4IN2B_V2_SendData((y_end >> 8) & 0xFF);
}

static void EPD_4IN2B_V2_SetCursor(int x, int y)
{
    EPD_4IN2B_V2_SendCommand(0x4E);
    /* x point must be the multiple of 8 or the last 3 bits will be ignored */
    EPD_4IN2B_V2_SendData((x >> 3) & 0xFF);
    EPD_4IN2B_V2_SendCommand(0x4F);
    EPD_4IN2B_V2_SendData(y & 0xFF);
    EPD_4IN2B_V2_SendData((y >> 8) & 0xFF);
//    EPD_4IN2B_V2_ReadBusy();
}

/******************************************************************************
function :	Wait until the busy_pin goes LOW
parameter:
******************************************************************************/
void EPD_4IN2B_V2_ReadBusy(void)
{
    while(DEV_Digital_Read(EPD_BUSY_PIN) == 1) {      //LOW: idle, HIGH: busy
        DEV_Delay_ms(100);
    }
    // do{
    //     // EPD_4IN2B_V2_SendCommand(0x71);
	// 	DEV_Delay_ms(50);
    // }while((DEV_Digital_Read(EPD_BUSY_PIN)));
    DEV_Delay_ms(50);
}

/******************************************************************************
function :	Turn On Display
parameter:
******************************************************************************/
void EPD_4IN2B_V2_TurnOnDisplay(void)
{
    
    EPD_4IN2B_V2_SendCommand(0x22);
    EPD_4IN2B_V2_SendData(0xC4);
    EPD_4IN2B_V2_SendCommand(0X20); // MASTER_ACTIVATION
    EPD_4IN2B_V2_SendCommand(0xFF); // TERMINATE_FRAME_READ_WRITE

    EPD_4IN2B_V2_ReadBusy();
}
void EPD_4IN2B_V2_TurnOnDisplay2(void)
{
    EPD_4IN2B_V2_Display(gImage_2in13,NULL);
}

/******************************************************************************
function :	Initialize the e-Paper register
parameter:
******************************************************************************/
void EPD_4IN2B_V2_Init(void)
{
    UBYTE Mode = EPD_4IN2B_V2_FULL;
    EPD_4IN2B_V2_Reset();
    
    EPD_4IN2B_V2_SendCommand(0x01); // DRIVER_OUTPUT_CONTROL
    EPD_4IN2B_V2_SendData((EPD_4IN2B_V2_HEIGHT - 1) & 0xFF);
    EPD_4IN2B_V2_SendData(((EPD_4IN2B_V2_HEIGHT - 1) >> 8) & 0xFF);
    EPD_4IN2B_V2_SendData(0x00);			// GD = 0; SM = 0; TB = 0;

    EPD_4IN2B_V2_SendCommand(0x0C);	// BOOSTER_SOFT_START_CONTROL
    EPD_4IN2B_V2_SendData(0xD7);
    EPD_4IN2B_V2_SendData(0xD6);
    EPD_4IN2B_V2_SendData(0x9D);

    EPD_4IN2B_V2_SendCommand(0x2C);	// WRITE_VCOM_REGISTER
    EPD_4IN2B_V2_SendData(0xA8);     // VCOM 7C

    EPD_4IN2B_V2_SendCommand(0x3A);	// SET_DUMMY_LINE_PERIOD
    EPD_4IN2B_V2_SendData(0x1A);			// 4 dummy lines per gate

    EPD_4IN2B_V2_SendCommand(0x3B);	// SET_GATE_TIME
    EPD_4IN2B_V2_SendData(0x08);			// 2us per line

    EPD_4IN2B_V2_SendCommand(0X3C);	// BORDER_WAVEFORM_CONTROL
    EPD_4IN2B_V2_SendData(0x03);

    EPD_4IN2B_V2_SendCommand(0X11);	// DATA_ENTRY_MODE_SETTING
    EPD_4IN2B_V2_SendData(0x03);			// X increment; Y increment

    //set the look-up table register
    EPD_4IN2B_V2_SendCommand(0x32);
    if(Mode == EPD_4IN2B_V2_FULL) {
        for (UWORD i = 0; i < 30; i++) {
            EPD_4IN2B_V2_SendData(EPD_4IN2B_V2_lut_full_update[i]);
        }
    } else if(Mode == EPD_4IN2B_V2_PART) {
        for (UWORD i = 0; i < 30; i++) {
            EPD_4IN2B_V2_SendData(EPD_4IN2B_V2_lut_partial_update[i]);
        }
    } else {
        // Debug("error, the Mode is EPD_4IN2B_V2_FULL or EPD_4IN2B_V2_PART");
    }
    EPD_4IN2B_V2_Display(gImage_2in13,NULL);

    // Display update control
    // EPD_4IN2B_V2_SendCommand(0x22);
    // EPD_4IN2B_V2_SendData(0x40);
}

/******************************************************************************
function :	Clear screen
parameter:
******************************************************************************/
void EPD_4IN2B_V2_Clear(void)
{
    UWORD Width, Height;
    Width = (EPD_4IN2B_V2_WIDTH % 8 == 0)? (EPD_4IN2B_V2_WIDTH / 8 ): (EPD_4IN2B_V2_WIDTH / 8 + 1);
    Height = EPD_4IN2B_V2_HEIGHT;

    EPD_4IN2B_V2_SetWindows(0, 0, EPD_4IN2B_V2_WIDTH, EPD_4IN2B_V2_HEIGHT);
    for (UWORD j = 0; j < Height; j++) {
        EPD_4IN2B_V2_SetCursor(0, j);
        EPD_4IN2B_V2_SendCommand(0x24);
        for (UWORD i = 0; i < Width; i++) {
            EPD_4IN2B_V2_SendData(0XFF);
        }
    }
    EPD_4IN2B_V2_TurnOnDisplay();

}

/******************************************************************************
function :	Sends the image buffer in RAM to e-Paper and displays
parameter:
******************************************************************************/
void EPD_4IN2B_V2_Display(const UBYTE *blackimage, const UBYTE *ryimage)
{
    UWORD Width, Height;
    Width = (EPD_4IN2B_V2_WIDTH % 8 == 0)? (EPD_4IN2B_V2_WIDTH / 8 ): (EPD_4IN2B_V2_WIDTH / 8 + 1);
    Height = EPD_4IN2B_V2_HEIGHT;

    EPD_4IN2B_V2_SetWindows(0, 0, EPD_4IN2B_V2_WIDTH, EPD_4IN2B_V2_HEIGHT);
    for (UWORD j = 0; j < Height; j++) {
        EPD_4IN2B_V2_SetCursor(0, j);
        EPD_4IN2B_V2_SendCommand(0x24);
        for (UWORD i = 0; i < Width; i++) {
            EPD_4IN2B_V2_SendData(blackimage[i + j * Width]);
        }
    }
    buffer_cpy_cnt =0;
    EPD_4IN2B_V2_TurnOnDisplay();
}

/******************************************************************************
function :	Enter sleep mode
parameter:
******************************************************************************/
void EPD_4IN2B_V2_Sleep(void)
{
    EPD_4IN2B_V2_SendCommand(0x10); //DEEP_SLEEP_MODE
    EPD_4IN2B_V2_SendData(0x01);
}
