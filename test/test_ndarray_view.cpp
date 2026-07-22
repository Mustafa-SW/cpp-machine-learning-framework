#include<ndarray.h>
#include<ndarray_view.h>
#include<cstdint>
int main()
{
NDArray n({3,3,3,4});
for(uint64_t i=0;i<3;i++)
{
for(uint64_t j=0;j<3;j++)
{
for(uint64_t k=0;k<3;k++)
{
for(uint64_t l=0;l<4;l++)
{
n[i][j][k][l]=7;
}
}
}
}

cout<<"The actual ndarray is :"<<endl;
for(int i=0;i<3;i++)
{
cout<<"Matrix "<<i<<" : "<<endl;
for(int j=0;j<3;j++)
{
for(int k=0;k<3;k++)
{
for(int l=0;l<4;l++)
{
cout<<n[i][j][k][l]<<" ";
}
cout<<endl;
}
cout<<endl;
}
cout<<endl;
}



NDArrayView nv(n,{1,0,0,0},{2,2,2,3},0);
nv.set({1,2,1,2},500);

cout<<"The ndarray view is :"<<endl;
for(uint64_t i=0;i<2;i++)
{
cout<<"Matrix "<<i<<" : "<<endl;
for(uint64_t j=0;j<3;j++)
{
for(uint64_t k=0;k<3;k++)
{
for(uint64_t l=0;l<4;l++)
{
cout<<nv.get({i,j,k,l})<<" ";
}
cout<<endl;di
}
cout<<endl;
}
cout<<endl;
}

return 0;
}