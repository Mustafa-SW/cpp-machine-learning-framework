#pragma once
#include<one_param_func.h>
#include<infix_expression.h>
#include<ndarray.h>
double sigmoid(double value);
double der_sigmoid(double value);

InfixExpression<double,NDArray *> operator-(double left,NDArray &right);
template<typename T1>
InfixExpression<T1 *,double> power(T1 &left,double e)
{
return InfixExpression<T1 *,double>(&left,'^',e);
}
template<typename T1,typename T2>
InfixExpression<T1 *,T2 *> pointwise_product(T1 &left,T2 &right)
{
return InfixExpression<T1 *,T2 *>(&left,'.',&right);
}
template<typename T,
typename=enable_if_t<disjunction_v<is_same<T,NDArray>,is_same<T,NDArrayView>,is_same<T,NDArrayTransposedView>>>>
one_param_func<T> sigmoid(T &obj)
{
return one_param_func(sigmoid,obj);
}
template<typename T,
typename=enable_if_t<disjunction_v<is_same<T,NDArray>,is_same<T,NDArrayView>,is_same<T,NDArrayTransposedView>>>>
one_param_func<T> log(T &obj)
{
return one_param_func(log,obj);
}
template<typename T,
typename=enable_if_t<disjunction_v<is_same<T,NDArray>,is_same<T,NDArrayView>,is_same<T,NDArrayTransposedView>>>>
one_param_func<T> der_sigmoid(T &obj)
{
return one_param_func(der_sigmoid,obj);
}
double binary_cross_entropy(const NDArray &y,const NDArray &y_hat);