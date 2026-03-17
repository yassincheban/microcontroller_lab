

#ifndef FONTS_H_
#define FONTS_H_

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/

typedef struct {
	const uint8_t* font;
	uint8_t x_size;
	uint8_t y_size;
	uint8_t offset;
	uint8_t numchars;
	uint8_t c_space;
 } CURRENT_FONT;



void setFont(uint8_t font);
void printxyChar(uint16_t x, uint16_t y, char c);
void printxyStr(uint16_t x, uint16_t y, char *str);


#ifdef __cplusplus
}
#endif


#endif /* FONTS_H_ */
