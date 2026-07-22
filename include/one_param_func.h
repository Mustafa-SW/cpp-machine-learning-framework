#pragma once
#include<type_traits>
#include<iostream>
using namespace std;
class NDArray;
class NDArrayTransposedView;
class NDArrayView;
template<typename T,
typename=enable_if_t<disjunction_v<is_same<T,NDArray>,is_same<T,NDArrayView>,is_same<T,NDArrayTransposedView>>>>
class one_param_func
{
public:
double (*func)(double);
T &obj;
one_param_func(double (*func)(double),T &obj):func(func),obj(obj){}
};