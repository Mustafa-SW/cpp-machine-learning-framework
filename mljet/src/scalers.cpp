#include<scalers.h>
namespace mljet
{
double min_max_scaler(double value,double min,double max)
{
return (value-min)/(max-min);
}
}