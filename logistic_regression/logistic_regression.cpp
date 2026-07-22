#define DATA_FILE "training-social-ads-scaled.csv"
#include<cstdint>
#include<csv_info.h>
#include<ml_functions.h>
#include<ml_utils.h>
#include<ndarray.h>
#include<ndarray_transposed_view.h>
using namespace std;
using namespace mljet;
int main()
{
csv_info csvinfo(DATA_FILE,0);
NDArray x({csvinfo.get_rows(),csvinfo.get_columns()});
NDArray y({csvinfo.get_rows()});
NDArray y_hat({csvinfo.get_rows()});
NDArray difference({csvinfo.get_rows()});
NDArray model({csvinfo.get_columns()});
NDArray::fill_random(model,0.0,1.0);
NDArray tmp({csvinfo.get_columns()});
NDArrayTransposedView x_transposed=x.get_transposed_view(true);
double learning_rate=1.0;
uint64_t number_of_training_cycles=20;
ml_utils::from_csv(csvinfo,x,y);
uint64_t i;
double cost;
for(i=1;i<=number_of_training_cycles;++i)
{
y_hat=x*model;
y_hat=sigmoid(y_hat);
cost=binary_cross_entropy(y,y_hat);
cout<<"Cost : "<<cost<<endl;
difference=y_hat-y;
tmp=x_transposed*difference;
tmp/=csvinfo.get_rows();
tmp*=learning_rate;
model-=tmp;
}
model.to_csv("model.csv");
return 0;
}