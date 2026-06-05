#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

#define EPOCHS 1000
#define MAX 4
#define m 4 // Samples
#define lr 0.01 //Learning rate
#define threshold 0.01

int age[m] = {10,20,30,40};
int weight[m] = {20,21,31,45};


typedef struct dataset_t {
  int* age;
  int* weight;
}dataset;

typedef struct params_t {
  float t0;
  float t1; 
} params;


void* updation(params* p, int dep, float indep)
{

    float inter0 = (p->t0 + p->t1 * dep) - indep;
    float inter = (lr / m) * inter0;


    p->t0 -= inter;
    p->t1 -= inter * dep;

    return NULL;
}


//cost_func 
//


int main() {

dataset d = {age, weight};


int no_s = m;
// Until t0, t1 is not updating so much until threshold
// t0_new - t0_old <= threshold;
//
//
    params p = {0.0f, 1.00f};




// do updates until threshold is reached
//

    float delta = INFINITY;
    int epoch = 0; 
    bool converged = false;
    while(epoch < EPOCHS) {
      printf("EPOCH no. : %d\n",  epoch);

        for(int i = 0; i < m; i++) {
        int x = *(d.age + i);
        float y = *(d.weight + i);
        float old_t0 = p.t0;
        float old_t1 = p.t1;
        updation(&p,x,y);
        float delta_t0 = p.t0 - old_t0;
        float delta_t1 = p.t1 - old_t1;
        delta = delta_t0 - delta_t1;
            if(fabsf(delta_t0) < threshold && fabsf(delta_t1) < threshold) {
              printf("Converged\n");
              converged = true;
              printf("y = %f + %f*x\n", p.t0, p.t1);
              break;

            }
        }

        if(converged){
          break;
        }

        epoch++;
    }


      if(!converged) {
      printf("DID NOT Converge\n");
      printf("y = %f + %f*x\n", p.t0, p.t1);
      }


return 0;



}
