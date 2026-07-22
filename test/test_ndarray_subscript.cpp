#include<ndarray.h>

int main()
{
NDArray n({3,5,2});
for(int i=0;i<3;i++)
{
for(int j=0;j<5;j++)
{
for(int k=0;k<2;k++)
{
n[i][j][k]=10.9;
}
}
}

for(int i=0;i<3;i++)
{
for(int j=0;j<5;j++)
{
for(int k=0;k<2;k++)
{
cout<<n[i][j][k]<<" ";
}
}
cout<<endl;
}


//n[2][4][1]=10.9;
//cout<<n[2][4][1]<<endl;

return 0;
}