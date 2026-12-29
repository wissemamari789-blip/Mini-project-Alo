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
double **allocat_Matrix(int n){
   double **M = (double **)malloc(n * sizeof(double*)) ;
  for (int i = 0; i < n; i++)
    M[i] = (double *)malloc(n * sizeof(double));
  return M; 
}
void fill_matrix(double **M, int n){
  if (M == NULL){
   printf("========THE ALLOCATION FAILD=======");
   return;
  }

   printf("Enter the elements\n");
  for (int i = 0; i < n; i++){
    for (int j = 0; j < n; j++){
      scanf("%lf", &M[i][j]);
    }
    printf("\n");
  } 
}
void fill_random(double **M , int n ){
    for (int i = 0 ; i < n  ; i++){
        for(int j = 0 ; j < n ; j++)  M[i][j] = rand() % 10 ; 
    }

}
//matrix zero 
void multiply_in_place(double **A, double **B, int n){
    double *tmp = malloc(n * sizeof(double)) ;//tmp is 1D array
    if(tmp == NULL ) exit(1) ; 
    for (int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            tmp[j] = 0 ;
            for(int k = 0; k < n; k++){
                tmp[j] += A[i][k] * B[k][j] ;       
      }
    }
        for (int  j = 0; j < n; j++) {
            A[i][j] = tmp[j] ; 
        }
  } 
  free(tmp) ;
}
void print_matrix(double **M, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%.2f\t", M[i][j]);
        }
        printf("\n");
    }
}
void free_matrix(double **M, int n){
  for (int i = 0; i < n; i++)
    free(M[i]);
  free(M);
}
int main (){
    int n ;
    printf("Enter the size of the matrix:");
    scanf("%d", &n);
    printf("\n====== Matrix A Allocation ======\n");
    double  **A = allocat_Matrix(n); 
    fill_matrix(A , n);

    printf("\n====== Matrix B Allocation ======\n");
    double  **B = allocat_Matrix(n); 
    fill_matrix(B , n);
    // Count extra memory allocated for C
    bytes_allocated = 0;
    clock_t start = clock();
    multiply_in_place(A, B,  n);
    clock_t end = clock();
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("\n====== Matrix C ======\n");
    print_matrix(A , n);
    printf("Size n = %d | Time = %.6f seconds | Extra Memory = %zu bytes\n",
           n, time_taken, bytes_allocated);

    free_matrix(A , n);  
    free_matrix(B , n);
     return 0;
}

