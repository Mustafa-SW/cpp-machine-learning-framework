#include<utils.h>
#include<stdint.h>
#include<iostream>
using namespace std;
using namespace mljet;
int main(int argc,char *argv[])
{
if(argc==1)
{
cout<<"Usage [test_trim string]"<<endl;
return 0;
}
string str(argv[1]);
trim(str);
cout<<"The new string is : ("<<str<<")"<<endl;
return 0;
}