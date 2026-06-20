#include <iostream>
#include <list>
#include <functional>
#include <stdlib.h>
#include <cstring>
#include <pthread.h>
#include <time.h>

int user_main(int argc, char **argv);

/* Demonstration on how to pass lambda as parameter.
 * "&&" means r-value reference. You may read about it online.
 */
void demonstration(std::function<void()> && lambda) {
  lambda();
}

typedef struct
{
  int low;
  int high;
  std::function<void(int)> lambda;
} thread_args_vector;

void* thread_func(void* ptr)
{
  thread_args_vector* t1 = ((thread_args_vector *) ptr);
  for(int i = t1->low; i < t1->high; i++)  // FIXED: Changed <= to <
  {
    t1->lambda(i);
  }
  return NULL;
}

void parallel_for(int low, int high, std::function<void(int)> &&lambda, int numThreads)
{
  struct timespec start, end;
  clock_gettime(CLOCK_MONOTONIC, &start);

  pthread_t tid[numThreads - 1];
  thread_args_vector args[numThreads];

  int chunk = (high-low + numThreads)/numThreads;
  
  for (int i=1; i<numThreads; i++) 
  {
    args[i].low= low + i*chunk;
    args[i].lambda = lambda;
    if (i == numThreads - 1)
    args[i].high = high;
    else
    args[i].high= low + (i+1)*chunk;  // FIXED: Removed -1
    if (pthread_create(&tid[i-1], NULL, thread_func, (void*) &args[i]) != 0)
    fprintf(stderr, "Error creating thread %d\n", i);

  }
  args[0].low  = low;
  if (low + chunk > high)  // FIXED: Removed -1
  args[0].high = high;
  else
  args[0].high = low + chunk;  // FIXED: Removed -1
  args[0].lambda = lambda;
  thread_func(&args[0]);
  for (int i=0; i<numThreads-1; i++) 
  {
    if (pthread_join(tid[i] , NULL) != 0)
    fprintf(stderr, "Error creating thread %d\n", i);
  }

  clock_gettime(CLOCK_MONOTONIC, &end);
  double elapsed_ms = (end.tv_sec - start.tv_sec) * 1000.0 + (end.tv_nsec - start.tv_nsec) / 1e6;

  printf("parallel_for(1D) executed in %.3f ms\n", elapsed_ms);
}

typedef struct
{
  int low1;
  int high1;
  int low2;
  int high2;
  std::function<void(int, int)> lambda;
} thread_args_matrix;

void* thread_func_matrix(void* ptr)
{
  thread_args_matrix* t1 = ((thread_args_matrix *) ptr);
  for(int i = t1->low1; i < t1->high1; i++)  // FIXED: Changed <= to <
  {
    for(int j = t1->low2; j < t1->high2; j++)  // FIXED: Changed <= to <
    {
      t1->lambda(i,j);
    }
  }
  return NULL;
}

void parallel_for(int low1, int high1, int low2, int high2, std::function<void(int, int)> &&lambda, int numThreads)
{
  struct timespec start, end;
  clock_gettime(CLOCK_MONOTONIC, &start);

  pthread_t tid[numThreads-1];
  thread_args_matrix args[numThreads];
  
  int chunk = (high1-low1+numThreads)/numThreads;

  for (int i=1; i<numThreads; i++) 
  {
    args[i].low1= low1 + i*chunk;
    args[i].lambda = lambda;
    if (i == numThreads - 1)
    args[i].high1 = high1;
    else
    args[i].high1= low1 + (i+1)*chunk;  // FIXED: Removed -1
    args[i].high2 = high2;
    args[i].low2 = low2;
    if (pthread_create(&tid[i-1], NULL, thread_func_matrix, (void*) &args[i]) != 0)
    {
      fprintf(stderr, "Error creating thread %d\n", i);
      exit(EXIT_FAILURE);
    }
  }
  args[0].low1  = low1;
  if (low1 + chunk > high1)  // FIXED: Removed -1
  args[0].high1 = high1;
  else
  args[0].high1 = low1 + chunk;  // FIXED: Removed -1
  args[0].high2 = high2;
  args[0].low2 = low2;
  args[0].lambda = lambda;
  thread_func_matrix(&args[0]);
  for (int i=0; i<numThreads-1; i++) 
  {
    if (pthread_join(tid[i] , NULL) != 0)
    fprintf(stderr, "Error creating thread %d\n", i);
  }
  
  clock_gettime(CLOCK_MONOTONIC, &end);
  double elapsed_ms = (end.tv_sec - start.tv_sec) * 1000.0 + (end.tv_nsec - start.tv_nsec) / 1e6;
  printf("parallel_for(2D) executed in %.3f ms\n", elapsed_ms);
}

int main(int argc, char **argv) {
  /* 
   * Declaration of a sample C++ lambda function
   * that captures variable 'x' by value and 'y'
   * by reference. Global variables are by default
   * captured by reference and are not to be supplied
   * in the capture list. Only local variables must be 
   * explicity captured if they are used inside lambda.
   */
  int x=5,y=1;
  // Declaring a lambda expression that accepts void type parameter
  auto /*name*/ lambda1 = /*capture list*/[/*by value*/ x, /*by reference*/ &y](void) {
    /* Any changes to 'x' will throw compilation error as x is captured by value */
    y = 5;
    std::cout<<"====== Welcome to Assignment-"<<y<<" of the CSE231(A) ======\n";
    /* you can have any number of statements inside this lambda body */
  };
  // Executing the lambda function
  demonstration(lambda1); // the value of x is still 5, but the value of y is now 5

  int rc = user_main(argc, argv);
 
  auto /*name*/ lambda2 = [/*nothing captured*/]() {
    std::cout<<"====== Hope you enjoyed CSE231(A) ======\n";
    /* you can have any number of statements inside this lambda body */
  };
  demonstration(lambda2);
  return rc;
}

#define main user_main