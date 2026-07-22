#include<ndarray.h>
#include<ml_functions.h>
#include<one_param_func.h>
#include<iostream>
using namespace std;

int main()
{
NDArray n1({2,2});
n1[0][0]=1;
n1[0][1]=2;
n1[1][0]=3;
n1[1][1]=4;

cout<<"n1 :"<<endl;
n1.print();

NDArray n2({2,2});
n2=sigmoid(n1);
cout<<"n2 :"<<endl;
n2.print();
return 0;
}