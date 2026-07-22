#include<stdio.h>
#include<time.h>
#include<stdlib.h>
int main()
{
FILE *f;
int r,c;
double value;
srand(time(NULL));
f=fopen("large_file.csv","wb");
for(r=1;r<=1200;++r)
{
for(c=1;c<=3;++c)
{
value=rand();
fprintf(f,"%lf,",value);
}
value=rand();
fprintf(f,"%lf\n",value);
}
fclose(f);
return 0;
}