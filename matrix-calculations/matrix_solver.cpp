#include <cassert>
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cmath>
//You may include more header files if you wish//

//////////////////////////////////////////////////////////////////////////
//Function Prototypes - You can add more to this if you wish, but do not
//change these functions
void ReadMatrix(std::string name,int& noRows,int& noCols,double**& matrix,
    double*& rhsVector);
void PrintMatrix(int noRows,int noCols,double** matrix);
//////////////////////////////////////////////////////////////////////////

int main()
{
    double** matrix;
    double* rhs_vector;
    int no_rows, no_cols;

    //Read in the appropriate matrix
    ReadMatrix("matrix_vector3.dat",no_rows,no_cols,matrix,rhs_vector);
    
    /////////////////////
    
    //Using Matrix Factorisation get U
    for (int i=2; i<=no_cols; i++)
    {
        //Compute Entries in U
        for (int j=1; j<=i-1; j++)
        {
            for (int k=1; k<=j-1; k++)
            {
                matrix[j-1][i-1] -= matrix[k-1][j-1] * matrix[k-1][k-1];
            }
            matrix[j-1][i-1] /= matrix[j-1][j-1];
        }

        //Compute Entries in D
        for (int k=1; k<=i-1; k++)
        {
            matrix[i-1][i-1] -= matrix[k-1][k-1] * pow(matrix[k-1][i-1], 2);
        }
    }

    //Multiplying b by the inverse of D
    for (int i=1; i<=no_cols; i++)
    {
        rhs_vector[i-1] *= pow(matrix[i-1][i-1], -1);

    }

    //Using Backward Substitution get the solution vector
    //Initialising the solution vector
    double* solution_vector;
    solution_vector = new double [no_rows];

    //Backward Substitution
    for (int i=no_cols; i>=1; i--)
    {
        solution_vector[i-1] = rhs_vector[i-1];

        for (int j=i+1; j<=no_cols; j++)
        {
            solution_vector[i-1] -= matrix[i-1][j-1] * solution_vector[j-1];
        }
    }

    //Printing the final solution vector
    std::cout << "The final solution vector is:" << std::endl;
    for (int i=1; i<=no_rows; i++)
    {
        std::cout << solution_vector[i-1] << "\n";
    }
    std::cout << std::endl;

    //Delete the solution vector
    delete [] solution_vector;

    /////////////////////

}

//////////////////////////////////////////////////////////////////////////
//Function Declarations - do not alter
//////////////////////////////////////////////////////////////////////////

//Function to read matrix and rhs vector from file
void ReadMatrix(std::string name,int& noRows,int& noCols,double**& matrix,
    double*& rhsVector)
{
    // Open the file
    std::ifstream readFile(name);
    assert(readFile.is_open());

    readFile >> noRows >> noCols;

    matrix = new double*[noRows];
    rhsVector = new double[noRows];

    for (int i=0;i<noRows;i++)
    {
        matrix[i] = new double[noCols];
        for (int j=0;j<noCols;j++)
        {
            readFile >> matrix[i][j];
        }
    }


    for (int i=0;i<noRows;i++)
    {
        readFile >> rhsVector[i];
    }

    readFile.close();
    return;
}

//Function to print matrix to the screen
void PrintMatrix(int noRows,int noCols,double** matrix)
{
    std::cout << "no_rows = " << noRows << ", no_cols = " << noCols << std::endl;

    for (int i=0; i < noRows; ++i)
    {
        for (int j=0; j < noCols; ++j)
        {
            if (j != 0) std::cout << " ";

            std::cout << std::setw(12) << std::setfill(' ') << std::setprecision(6) << matrix[i][j];
        }
        std::cout << std::endl;
    }
}