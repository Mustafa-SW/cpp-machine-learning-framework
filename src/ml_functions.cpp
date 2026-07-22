#include<ml_functions.h>
#include<math.h>
double sigmoid(double value)
{
return 1/(1+exp(-value));
}
double der_sigmoid(double value)
{
return sigmoid(value)*(1-sigmoid(value));
}
InfixExpression<double,NDArray *> operator-(double left,NDArray &right)
{
return InfixExpression(left,'-',&right);
}
double binary_cross_entropy(const NDArray &y,const NDArray &y_hat)
{
uint64_t y_rows;
y_rows=y.get_dimensions()[0];
double y_value;
double y_hat_value;
double cost=0.0;
for(uint64_t i=0;i<y_rows;++i)
{
y_value=y.get({i});
y_hat_value=y_hat.get({i});
cost+=((y_value*log(y_hat_value))+((1-y_value)*log(1-y_hat_value)));
}
return -(cost/y_rows);
}