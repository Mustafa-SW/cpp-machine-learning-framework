#include<ndarray.h>
#include<ndarray_view.h>
#include<cstdint>
int main()
{
vector<uint64_t> d={3,3,4};
NDArray *n;
n=new NDArray({d[0],3,3,4});

for(int i=0;i<3;i++)
{
cout<<d[i]<<endl;
}
return 0;
}