#include <iostream>
#include <vector>

using namespace std;

int main()
{
   vector<int> myNumber = {2, 1, 4, 2, 6, 9, 6, 10, 2, 0, 5};

   cout << "The content of "
           "myNumber"
           " vectors is : [";
   for (int numbers : myNumber)
   {
      cout << " " << numbers << " ";
   }
   cout << "]";
   cout << endl;

   cout << "\nThe size of the vector is : " << myNumber.size();
   cout << "\nThe maximum size of the vector is : " << myNumber.max_size();
   cout << "\nThe capacity of the vector is : " << myNumber.capacity();
   cout << "\nIs the vector empty? : ";
   if (myNumber.empty())
   {
      cout << "Yes, the vector is empty" << endl;
   }
   else
   {
      cout << "No, the vector is not empty" << endl;
   };

   // I'm going to resize the vector to zero
  
   cout << "\nIs the vector empty? : ";
   if (myNumber.empty())
   {
      cout << "Yes, the vector is empty" << endl;
   }
   else
   {
      cout << "No, the vector is not empty" << endl;
   };
   cout << "The content of "
           "myNumber"
           " vectors is : [";
   for (int numbers : myNumber)
   {
      cout << numbers << ", ";
   }
   cout << "]";
   cout << endl;

   // I'm going to show every element of the vector independently
   for (int i = 0; i < myNumber.size(); i++)
   {
      cout << i + 1 << ". " << myNumber[i] << endl;
   }

   cout << "The first element is : " << myNumber.front() << endl;
   cout << "The last element is : " << myNumber.back() << endl;

   // I gonna show u about statistics
   float sum = 0;
   int min = myNumber[0];
   int max = myNumber[0];

   cout << "The average is : ";
   for (int i = 0; i < myNumber.size(); i++)
   {
      sum = sum + myNumber[i];
      if (myNumber[i] < min)
      {
         min = myNumber[i];
      }
      if (myNumber[i] > max)
      {
         max = myNumber[i];
      }
   }
   float average = sum / myNumber.size();
   cout << average << endl;

   cout << "The maximum value is : ";
   cout << max << endl;
   cout << "The minimum value is : ";
   cout << min << endl;

   cout << "The fluctuation is : ";
   cout << myNumber.back() - myNumber.front() << endl;

   cout << "Sorted vector : ";
   for (int i = 1; i < myNumber.size(); i++)
   {
      int temp = myNumber[i];
      int j = i - 1;

      while (j >= 0 && myNumber[j] > temp)
      {
         myNumber[j + 1] = myNumber[j];
         j--;
      }
      myNumber[j + 1] = temp;
   }

   for (int i = 0; i < myNumber.size(); i++)
   {
      cout << myNumber[i] << " ";
   }

   // The median value of the vector
   cout << "\nThe median value of the vector : ";
   if(myNumber.size() % 2 == 0){
   int mid = myNumber.size() / 2;
   double medianGenap = (myNumber[mid - 1] + myNumber[mid]) / 2;
   cout << medianGenap; 
   } else {
   int mid = myNumber.size() / 2;
   double medianGanjil = myNumber[mid];
   cout << medianGanjil; 
   }
}
