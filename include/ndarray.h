#pragma once
#include<time.h>
#include<sstream>
#include<utils.h>
#include<fstream>
#include<vector>
#include<stdint.h>
#include<iostream>
#include<algorithm>
#include<numeric>
#include<random>
#include<chrono>
#include<ndarray_transposed_view.h>
#include<ndarray_view.h>
#include<infix_expression.h>
#include<one_param_func.h>
#include<ml_functions.h>
using namespace std;
using namespace mljet;
class NDArrayTransposedView; // forward declration is important
class NDArrayView;
class NDArray
{
private:
vector<double> data;
vector<uint64_t> dimensions;
vector<uint64_t> indexComputationData;
NDArray();
uint64_t get_index(vector<uint64_t> &indices);
// inner class starts
class NDArrayNode
{
private:
NDArray *ndArray;
uint8_t dimension_index;
uint64_t index;
public:
NDArrayNode(NDArray *ndArray,uint8_t dimension_index,uint64_t index)
{
this->ndArray=ndArray;
this->dimension_index=dimension_index;
this->index=index;
}
NDArrayNode operator[](uint64_t index)
{
uint64_t calculatedIndex=this->index+(this->ndArray->indexComputationData[this->dimension_index+1]*index);
return NDArrayNode(this->ndArray,this->dimension_index+1,calculatedIndex);
}
operator double()
{
return this->ndArray->data[this->index];
}
NDArrayNode & operator=(double value)
{
this->ndArray->data[this->index]=value;
return *this;
}
};

// innner class ends
friend class NDArrayNode;
public:
NDArray(vector<uint64_t> d);
void set(const vector<uint64_t> &indexes,const double value);
double get(const vector<uint64_t> &indexes) const;
vector<uint64_t> get_dimensions() const;
void print();
double sum();

void pointwise_product(InfixExpression<NDArray *,NDArray *> &expression);
void divide(InfixExpression<NDArray *,NDArray *> &expression);
void add(InfixExpression<NDArray *,NDArray *> &expression);
void subtract(InfixExpression<NDArray *,NDArray *> &expression);
void subtract(InfixExpression<double,NDArray *> &expression);
void multiply(InfixExpression<NDArray *,NDArray *> &expression);
void multiply(InfixExpression<NDArrayTransposedView *,NDArray *> &expression);
void multiply(InfixExpression<NDArray *,NDArrayTransposedView *> &expression);
void power(InfixExpression<NDArray *,double> &expression);
void operator*=(double value);
void operator/=(double value);
void operator+=(double value);
void operator-=(double value);
void operator-=(NDArray &other);
InfixExpression<NDArray *,NDArray *> pointwise_product(NDArray &right);
InfixExpression<NDArray *,NDArray *> operator*(NDArray &right);
InfixExpression<NDArray *,NDArray *> operator/(NDArray &right);
InfixExpression<NDArray *,NDArray *> operator+(NDArray &right);
InfixExpression<NDArray *,NDArray *> operator-(NDArray &right);
InfixExpression<NDArray *,double> operator-();
InfixExpression<NDArray *,NDArrayTransposedView *> operator*(NDArrayTransposedView &right);
NDArray operator/(double value);
NDArray operator*(double value);
NDArray operator+(double value);
NDArray operator-(double value);
NDArray & operator=(InfixExpression<NDArray *,NDArray *> expression);
NDArray & operator=(InfixExpression<NDArrayTransposedView *,NDArray *> expression);
NDArray & operator=(InfixExpression<NDArray *,NDArrayTransposedView *> expression);
NDArray & operator=(InfixExpression<NDArray *,double> expression);
NDArray & operator=(InfixExpression<double,NDArray *> expression);
NDArrayTransposedView get_transposed_view(bool is_read_only);
static NDArray from_2d_csv(const string &csv_name,uint32_t skip_lines);
static void copy(NDArray &target,const vector<uint64_t> &target_from,
const NDArray &source,const vector<uint64_t> &source_from,
const vector<uint64_t> &source_to);
static void fill(NDArray &ndArray,const vector<uint64_t> &from,const vector<uint64_t> &to,double value);
static void fill_random(NDArray &ndArray,double min,double max);
void to_binary(const string &file_name);
static NDArray from_binary(const string &file_name);
NDArrayNode operator[](uint64_t index);
template<typename T>
NDArray & operator=(one_param_func<T> wrapper)
{
if constexpr(is_same_v<T,NDArray>)
{
uint64_t idx=0;
for(auto value:wrapper.obj.data)
{
this->data[idx]=wrapper.func(value);
idx++;
}
}
if constexpr(is_same_v<T,NDArrayTransposedView>)
{
if(this->dimensions.size()==1)
{
uint64_t idx=0;
for(auto value:wrapper.obj.ndarray->data)
{
this->data[idx]=wrapper.func(value);
idx++;
}
}
else
{
int howMany2DArrays=1;
size_t sz=this->dimensions.size();
for(int i=sz-3;i>=0;--i)
{
howMany2DArrays*=this->dimensions[i];
}
int rows=this->dimensions[sz-2];
int columns=this->dimensions[sz-1];
double *rightPtr=wrapper.obj.ndarray->data.data();
double *leftPtr=this->data.data();
int r,c;
auto fn=wrapper.func;
for(int j=1;j<=howMany2DArrays;++j)
{
for(c=0;c<columns;++c)
{
for(r=0;r<rows;++r)
{
leftPtr[r*columns+c]=fn(rightPtr[c*rows+r]);
}
}
}
} // else ends
}
return *this;
}

friend class NDArrayTransposedView;
friend class NDArrayView;
};