#include<ndarray.h>
#include<iostream>

using namespace std;
int main()
{
NDArray n1({2,3});
NDArray n2({3});

for(int i=0;i<2;i++)
{
for(int j=0;j<3;j++)
{
n1[i][j]=30;
}
}
cout<<"n1 : "<<endl;
n1.print();
NDArray::copy(n2,{0},n1,{0,0},{0,2});
cout<<"n2 : "<<endl;
n2.print();
return 0;
}