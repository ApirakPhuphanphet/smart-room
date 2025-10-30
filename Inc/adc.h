#include <stdint.h>

#ifndef ADC_H_
#define ADC_H_

void adc_init(void);
float read_adc(uint8_t channel);

#endif /* ADC_H_ */
