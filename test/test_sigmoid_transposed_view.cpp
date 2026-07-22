#include<ml_functions.h>
#include<cstdint>
#include<ndarray.h>
#include<iostream>
using namespace std;
int main()
{
NDArray n({3,5});
double value=1.0;
for(uint64_t r=0;r<3;++r)
{
for(uint64_t c=0;c<5;++c)
{
n.set({r,c},value++);
}
}
NDArrayTransposedView nv=n.get_transposed_view(true);
NDArray n2({5,3});
n2=sigmoid(nv);
n2.print();
return 0;
}