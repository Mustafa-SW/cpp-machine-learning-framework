#include<ndarray.h>
#include<ndarray_transposed_view.h>
#include<iostream>
#include<cstdint>
#include<iomanip>
using namespace std;
template<typename T>
void print_2d(T &n)
{
auto d=n.get_dimensions();
if(d.size()!=2)
{
cout<<"Not a 2D Array"<<endl;
return;
}
auto rows=d[0];
auto columns=d[1];
for(uint64_t e=0;e<rows;++e)
{
for(uint64_t f=0;f<columns;++f)
{
cout<<setw(10)<<n.get({e,f});
}
cout<<endl;
}
}
int main()
{
NDArray n({4,3});
uint64_t e;
uint64_t f;
double value=1.0;
for(e=0;e<4;++e)
{
for(f=0;f<3;++f)
{
n.set({e,f},value++);
}
}
cout<<"n matrix"<<endl;
print_2d(n);
NDArrayTransposedView nt=n.get_transposed_view(true);
print_2d(nt);
NDArray product({3,3});
product=nt*n;
cout<<"---- product -----"<<endl;
print_2d(product);
return 0;