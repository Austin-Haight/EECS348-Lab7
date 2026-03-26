
#include <iostream>
#include <fstream>
#include <string>

using namespace std;

const int SIZE = 4; // Global variable for matrix size

class Matrix {
private:
  int data[SIZE][SIZE];  // 2D array for matrix data (using int for simplicity)

public:
  // 1. Read values from stdin into a matrix
  void readFromStdin();

  Matrix()
  {
    for(int i=0;i<SIZE;i++)
    {
      for(int j=0;j<SIZE;j++)
      {
        data[i][j]=0;
      }
    }
  }

  Matrix(int (&values)[SIZE*SIZE])
  {
    for(int i=0;i<SIZE;i++)
    {
      for(int j=0;j<SIZE;j++)
      {
        data[i][j]=values[(SIZE*i)+j];
      }
    }
  }

  // 2. Display a matrix
  void display() const
  {
    for(int i=0;i<SIZE;i++)
    {
      for(int j=0;j<SIZE;j++)
      {
        cout<<data[i][j]<<" ";
      }
      cout<<"\n";
    }
  }

  // 3. Add two matrices (operator overloading for +)
  Matrix operator+(const Matrix& other) const
  {
    int sums[SIZE*SIZE];
    for(int i=0;i<SIZE;i++)
    {
      for(int j=0;j<SIZE;j++)
      {
        sums[(SIZE*i)+j]=data[i][j]+other.data[i][j];
      }
    }
    return Matrix(sums);
  }

  // 4. Multiply two matrices (operator overloading for *)
  Matrix operator*(const Matrix& other) const
  {
    int products[SIZE*SIZE];
    for(int i=0;i<SIZE;i++)
    {
      for(int j=0;j<SIZE;j++)
      {
        int t=0;
        for(int k=0;k<SIZE;k++)
        {
          t+=data[i][k]*data[k][j];
        }
        products[(SIZE*i)+j]=t;
      }
    }
    return Matrix(products);
  }

  // 5. Compute the sum of matrix diagonal elements
  int sumOfDiagonals() const
  {
    int sum=0;
    for(int i=0;i<SIZE;i++)
    {
      sum+=data[i][i];
      sum+=data[i][(SIZE-1)-i];
    }
    return sum;
  }

  // 6. Swap matrix rows
  void swapRows(int row1, int row2)
  {
    if(row1>=SIZE||row2>=SIZE) return;
    if(row1==row2) return;
    int temp[SIZE];
    for(int i=0;i<SIZE;i++)
    {
      temp[i]=data[row1][i];
      data[row1][i]=data[row2][i];
      data[row2][i]=temp[i];
    }
  }
};

int main() {
  // get the filepath
  string filePath = "matrix-data.txt";

  // Open the file using ifstream
  ifstream file(filePath);

  // confirm file opening
  if (!file.is_open())
  {
      // print error message and return
      cerr << "Failed to open file: " << filePath << endl;
      return 1;
  }

  Matrix mat1, mat2;
  int prep[SIZE*SIZE];
  for(int i=0;i<SIZE*SIZE;i++)
  {
    file>>prep[i];
  }
  mat1=Matrix(prep);
  for(int i=0;i<SIZE*SIZE;i++)
  {
    file>>prep[i];
  }
  mat2=Matrix(prep);

  Matrix sum = mat1 + mat2;
  cout << "Sum of matrices:" << endl;
  sum.display();

  Matrix product = mat1 * mat2;
  cout << "Product of matrices:" << endl;
  product.display();

  cout << "Sum of diagonals of Matrix 1: " << mat1.sumOfDiagonals() << endl;

  mat1.swapRows(0, 2);
  cout << "Matrix 1 after swapping rows:" << endl;
  mat1.display();

  return 0;
}
