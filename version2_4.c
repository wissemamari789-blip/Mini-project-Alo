#include <stdio.h>
#include <stdlib.h>
#include <time.h>
size_t bytes_allocated = 0 ; // size_t is an unsigned integer type used for memory sizes 
void *my_malloc(size_t size) {
    void *p = malloc(size) ;
    if (p== NULL){
        printf("Memory allocation failed \n");
        exit(1) ;
    }
    bytes_allocated += size;
    return p ;
}
double *allocat_Matrix(int n){
  return  my_malloc((size_t)n * n * sizeof(double)); 
}
void fill_matrix(double *M, int n){
  if (M == NULL){
   printf("========THE ALLOCATION FAILD=======");
   return;
  }

   printf("Enter the elements\n");
  for (int i = 0; i < n; i++)
  {
    for (int j = 0; j < n; j++)
    {
      scanf("%lf", &M[i*n + j]);
    }
    printf("\n");
  } 
}
void fill_random(double *M , int n ){
    for (int i = 0 ; i < n *n ; i++){
        M[i] = rand() % 10 ; 
    }

}
void matrix_zero(double *M , int n) {
    for (int i = 0; i < n*n ; i++) {
        M[i] = 0.0 ;
    }
}
void multiply_optimized(double *A, double *B, double *C, int n){
  for (int i = 0; i < n; i++){
    for(int k = 0; k < n; k++){
       double r = A[i*n + k];//store A[i][k] in r so that it does not need to re-read it again during each iteration of j 
      for(int j = 0; j < n; j++){
         C[i*n + j] += r * B[k*n + j];// Direct collection    
      }
    }
  } 
}
void print_matrix(double *M, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%.2f\t", M[i*n + j]);
        }
        printf("\n");
    }
}
int main (){
    int n ;
    printf("Enter the size of the matrix:");
    scanf("%d", &n);
    printf("\n====== Matrix A Allocation ======\n");
    double  *A = allocat_Matrix(n); 
    fill_random(A , n);

    printf("\n====== Matrix B Allocation ======\n");
    double  *B = allocat_Matrix(n); 
    fill_random(B , n);
    // Count extra memory allocated for C
    bytes_allocated = 0;
    double *C = allocat_Matrix(n);
    matrix_zero(C , n);
    clock_t start = clock();
    multiply_optimized(A, B, C, n);
    clock_t end = clock();
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("\n====== Matrix C ======\n");
    print_matrix(C , n);
    printf("Size n = %d | Time = %.6f seconds | Extra Memory = %zu bytes\n",
           n, time_taken, bytes_allocated);

    free(A);  
    free(B);
    free(C);
     return 0;
}

