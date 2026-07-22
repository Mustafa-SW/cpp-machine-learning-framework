#include<stdio.h>
#include<float.h>
#include<stdlib.h> // later on change the buffer size to 1024*1024*4 (4MB)
#define BUFFER_SIZE 1024
#define isdigit(c) ((c) >= '0' && (c) <= '9')

int main(int argc,char *argv[])
{
unsigned char *buffer;
FILE *source_file,*target_file;
double *max,*min;
size_t columns;
size_t i;
size_t read_count;
size_t number_of_columns_to_scale;
double a; // required for logic of atof
int e; // required for logic of atof
unsigned char c; // required for logic of atof

if(argc!=3)
{
printf("source file name and target file name required as arguments\n");
}

source_file=fopen(argv[1],"rb");
if(source_file==NULL)
{
printf("%s not found\n",argv[1]);
return 1;
}

buffer=(unsigned char *)malloc(sizeof(unsigned char)*BUFFER_SIZE);
if(buffer==NULL)
{
printf("Low memory\n");
return 1;
}

columns=1;
while(1)
{
read_count=fread(buffer,1,BUFFER_SIZE,source_file);
if(read_count==0)
{
printf("Invalid contents of %s\n",argv[1]);
fclose(source_file);
free(buffer);
return 1;
}

for(i=0;i<read_count && buffer[i]!='\n';++i)
{
if(buffer[i]==',') ++columns;
}

if(i<read_count) break;
}

// we have information about number of columns
rewind(source_file);
number_of_columns_to_scale=columns-1; 
max=(double *)malloc(sizeof(double)*number_of_columns_to_scale);
if(max==NULL)
{
printf("low memory\n");
free(buffer);
fclose(source_file);
return 1;
}
min=(double *)malloc(sizeof(double)*number_of_columns_to_scale);
if(min==NULL)
{
printf("low memory\n");
free(buffer);
free(max);
fclose(source_file);
return 1;
}
for(i=0;i<number_of_columns_to_scale;++i)
{
min[i]=DBL_MAX; // max possible double
max[i]=-DBL_MAX; //min possible double
}

a=0.0;
e=0;
while(1)
{
read_count=fread(buffer,1,BUFFER_SIZE,source_file);
if(read_count==0) break; 
 
// the file handling code 
i=0;
while(1)
{
 if(i>=read_count) break;

 while(i<read_count && isdigit(buffer[i])) 
 {
 c=buffer[i];
 a=a*10.0+(c-'0');
 i++;
 }
 
 if (buffer[i] == '.') 
 { 
 i++;
 while (i<read_count && isdigit(buffer[i])) 
 {
 c=buffer[i];
 a = a*10.0 + (c - '0');
 e = e-1;
 i++;
 }
 }

 if (buffer[i] == 'e' || buffer[i] == 'E') 
 {
 int sign = 1;
 int x = 0;
 i++;
 c = buffer[i];
 if (c == '+')
 {
 i++;
 c = buffer[i];
 }
 else if(c=='-') 
 {
 i++;
 c = buffer[i];
 sign = -1;
 }

 
 while(i<read_count && isdigit(buffer[i])) 
 {
 x = x*10 + (c - '0');
 c = buffer[i];
 i++;
 }

 e += x*sign;
 }

 while (e > 0) 
 {
 a *= 10.0;
 e--;
 }

 while (e < 0)
 {
 a *= 0.1;
 e++;
 }

if(buffer[i]==',' || buffer[i]=='\n' || feof(source_file))
{
printf("%lf\n",a);
i++;
a=0.0;
e=0;
}
} // inner while loop ends
} // outer while loop ends

return 0;
}