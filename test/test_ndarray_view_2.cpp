#include<ndarray.h>
#include<ndarray_view.h>
#include<cstdint>

int main()
{
NDArray n({3,4,5,6,7});

for(uint64_t i=0;i<3;i++)
{
for(uint64_t j=0;j<4;j++)
{
for(uint64_t k=0;k<5;k++)
{
for(uint64_t l=0;l<6;l++)
{
for(uint64_t m=0;m<7;m++)
{
n[i][j][k][l][m]=0;
}
}
}
}
}

cout<<"The actual ndarray is : "<<endl;
n.print();

NDArrayView nv(n,{1,0,0,0,0},{2,3,4,5,6},false);
nv.set({0,0,0,0,0},500);


cout<<"The ndarray view is :"<<endl;

for(uint64_t i=0;i<2;i++)  // The dimensions of ndarray_view (nv) will be [2,4,5,6,7]
{
for(uint64_t j=0;j<4;j++)
{
for(uint64_t k=0;k<5;k++)
{
for(uint64_t l=0;l<6;l++)
{
for(uint64_t m=0;m<7;m++)
{
cout<<"["<<i<<"]"<<"["<<j<<"]"<<"["<<k<<"]"<<"["<<l<<"]"<<"["<<m<<"]";
cout<<"=";
cout<<nv.get({i,j,k,l,m})<<endl;
}
}
}
}
}

return 0;
}