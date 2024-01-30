

# Micromouse Practical

## Docs:

https://tumde-my.sharepoint.com/:f:/g/personal/julius_horsch_tum_de/Er47gG7BPWBMgl5fdyBiXfsBwH-gcVQx_x-f2EkGnkLjBA?e=8ufV1M


## Code TODOs:

### ADC/Sensors

- [] Write proper conversion function of unsigned integer output by AD1 to sensor distance (and put in DMA interrupt probably)

- [] Add 4 further analog inputs ANi for all 5 sensors (configure TRISx in IOConfig.c, configure setupADC1() in adc.c)(SMPI, AD1CSSL))

- [] Extend memory allocation in dma.c (allocate now 5x16 instead of 1x16 unsigned integers probably? butter size)

- [] Check, is interrupt priority of AD1 and DMA4 correct? Should both have 5, or could they interfere?
