#include<ndarray.h>
#include<vector>
#include<cstdint>

int main()
{
vector<uint64_t> v={2,3,4,5};

for(int i=0;i<4;i++)
{
NDArray n({v[i]});
n[0]=1;
n.print();
}

return 0;
}