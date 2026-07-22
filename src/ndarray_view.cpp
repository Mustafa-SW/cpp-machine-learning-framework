#include<ndarray_view.h>
#include<cstdint>
#include<vector>
#include<ndarray.h>
using namespace std;

NDArrayView::NDArrayView(NDArray &ndArray,const vector<uint64_t> &from,const vector<uint64_t> &to,bool is_read_only)
{
if(from.size()!=to.size() || from.size()!=ndArray.dimensions.size())
{
throw new invalid_argument("Dimensions are invalid");
}
this->ndArray=&ndArray;
int idx;
uint64_t sz=from.size();
for(idx=0;idx<sz;++idx)
{
if(from[idx]>=ndArray.dimensions[idx] || to[idx]>=ndArray.dimensions[idx] || from[idx]>to[idx])
{
throw new invalid_argument("Dimensions are invalid");
}
this->dimensions.push_back(to[idx]-from[idx]+1);
}
this->ndArray=&ndArray;
this->from=from;
this->to=to;
this->is_read_only=is_read_only;
uint64_t dimensions_vector_size=this->dimensions.size();
if(this->dimensions.size()==1) // 1D
{
rows_in_a_matrix=1;
columns_in_a_matrix=this->dimensions[dimensions_vector_size-1];
}
else if(this->dimensions.size()==2) // 2D
{
rows_in_a_matrix=this->dimensions[dimensions_vector_size-2];
columns_in_a_matrix=this->dimensions[dimensions_vector_size-1];
}
else // more than 2D
{
uint64_t number_of_matrices;
uint64_t end_point=this->ndArray->dimensions.size()-2;
number_of_matrices=1;
for(uint64_t i=0;i<=end_point;++i)
{
number_of_matrices*=this->ndArray->dimensions[i];
}
this->base_indices.resize(number_of_matrices);
rows_in_a_matrix=this->ndArray->dimensions[dimensions_vector_size-2];
columns_in_a_matrix=this->ndArray->dimensions[dimensions_vector_size-1];
uint64_t k=0;
uint64_t number_of_elements_in_matrix=rows_in_a_matrix*columns_in_a_matrix;
for(auto &t:this->base_indices)
{
t=k;
k+=number_of_elements_in_matrix;
}
}
}

uint64_t NDArrayView::get_index(const vector<uint64_t> &indices)
{
bool is_valid=true;
if(indices.size()!=this->dimensions.size())
{
is_valid=false;
}
uint64_t idx;
uint64_t sz=indices.size();
for(idx=0;idx<sz;++idx)
{
if(indices[idx]>=this->dimensions[idx])
{
is_valid=false;
break;
}
}
if(is_valid==false)
{
ostringstream oss;
oss<<"Invalid range ";
for(auto j:indices) oss<<"["<<j<<"]";
oss<<" - ";
for(auto j:to) oss<<"["<<j<<"]";
oss<<", size of array is ";
for(auto j:ndArray->dimensions) oss<<"["<<j<<"]";
throw invalid_argument(oss.str());
}
// indices are valid
uint64_t row_index;
uint64_t column_index;
if(this->base_indices.size()==0)
{
if(this->dimensions.size()==1) // 1D
{
column_index=this->from[0]+indices[0];
return column_index;
}
else // 2D
{
row_index=from[0]+indices[0];
column_index=from[1]+indices[1];
return row_index*columns_in_a_matrix+column_index;
}
}
else // more than 2D
{
//calculate from indices, which matrix is being talked about
uint64_t dimensions_vector_size=this->dimensions.size();
vector<uint64_t> sum_vector;
sum_vector.resize(dimensions_vector_size-2);
// sum_vector should not have sum of last 2 elements
uint64_t ep=dimensions_vector_size-3;
for(int i=0;i<=ep;i++)
{
sum_vector[i]=from[i]+indices[i];
}
uint64_t matrix_index=0;
uint64_t multiplier=1;
for(int i=ep;i>=0;i--)
{
matrix_index+=sum_vector[i]*multiplier;
multiplier*=this->ndArray->dimensions[i];
}
uint64_t base_index=base_indices[matrix_index];
row_index=from[dimensions_vector_size-2]+indices[dimensions_vector_size-2];
column_index=from[dimensions_vector_size-1]+indices[dimensions_vector_size-1];
return base_index+(row_index*columns_in_a_matrix+column_index);
}
}
void NDArrayView::set(const vector<uint64_t> &indices,double value)
{
this->ndArray->data[this->get_index(indices)]=value;
}
double NDArrayView::get(const vector<uint64_t> &indices)
{
return this->ndArray->data[this->get_index(indices)];
}