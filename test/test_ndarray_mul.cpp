#include<ndarray.h>

int main()
{
NDArray n1({2,2});
NDArray n2({2,2});

int value=1;
for(int i=0;i<2;i++)
{
for(int j=0;j<2;j++)
{
n1[i][j]=value;
value++;
}
}

cout<<"NDArray n1 : "<<endl;
n1.print();

value=1;
for(int i=0;i<2;i++)
{
for(int j=0;j<2;j++)
{
n2[i][j]=value;
value++;
}
}

cout<<"NDArray n2 : "<<endl;
n2.print();

cout<<"NDArray n3 : "<<endl;
NDArray n3({2,2});
n3=n1*n2;

n3.print();

return 0;
}