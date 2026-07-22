#include<utils.h>
#include<stdint.h>
#include<iostream>
using namespace std;
using namespace mljet;
int main(int argc,char *argv[])
{
if(argc==1)
{
cout<<"Usage [test_to_double string]"<<endl;
return 0;
}
string str(argv[1]);
double d=to_double(str);
cout<<"The double value is : "<<d<<endl;
return 0;
}