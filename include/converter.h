#ifndef CONVERTER_H
#define CONVERTER_H

/*
 * Unit IDs are 1-based to match menu selections:
 *   Length:       1=mm, 2=cm, 3=m, 4=km, 5=in, 6=ft, 7=yd, 8=mi
 *   Mass:         1=mg, 2=g, 3=kg, 4=t, 5=oz, 6=lb
 *   Temperature:  1=C, 2=F, 3=K
 *   Area:         1=mm2, 2=cm2, 3=m2, 4=km2, 5=ft2, 6=yd2, 7=acre, 8=ha
 *   Volume:       1=mL, 2=L, 3=m3, 4=US gal, 5=US qt, 6=US fl oz
 *   Time:         1=s, 2=min, 3=hr, 4=day
 *   Speed:        1=m/s, 2=km/h, 3=mph, 4=knot
 *   Data Storage: system 1=Decimal (SI: 1=B, 2=kB, 3=MB, 4=GB, 5=TB)
 *                 system 2=Binary  (IEC: 1=B, 2=KiB, 3=MiB, 4=GiB, 5=TiB)
 */

enum DataStorageSystem {
    STORAGE_DECIMAL_SI = 1,
    STORAGE_BINARY_IEC = 2
};

void converterMenu(void);

int convertLength(double value, int fromUnit, int toUnit, double *result);
int convertMass(double value, int fromUnit, int toUnit, double *result);
int convertTemperature(double value, int fromUnit, int toUnit, double *result);
int convertArea(double value, int fromUnit, int toUnit, double *result);
int convertVolume(double value, int fromUnit, int toUnit, double *result);
int convertTime(double value, int fromUnit, int toUnit, double *result);
int convertSpeed(double value, int fromUnit, int toUnit, double *result);
int convertDataStorage(double value, int fromUnit, int toUnit,
                       int system, double *result);

#endif /* CONVERTER_H */
