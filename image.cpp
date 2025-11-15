#include <iostream>
#include <fstream>
#include <ctime>
#include <cstdlib>
#include <sstream>
#include <vector>
#include <algorithm>
using namespace std;

int main()
{
    /*ofstream image;

    srand(time(0));

    image.open("imag.ppm");

    if(image.is_open())
    {
        //lets place header info
        image<<"P3"<<endl;
        image<<"250 250"<<endl;
        image<<"255"<<endl;

        for (int y = 0; y < 250; y++)
        {
            for (int x = 0; x < 250; x++)
            {
                image<< rand()%255 << " " << rand()%255 << " " << rand()%255 <<endl;
            }
            
        }
        
        
    }
    image.close();

*/
    ifstream image;
    ofstream newimage;

    image.open("akhi222222.ppm");
    newimage.open("toto1.ppm");
    string type="" ,width="",height="", RGB="";
    image>> type;
    image>> width;
    image>> height;
    image>> RGB;

    cout<<type<<width<<height<<RGB<<endl;

    newimage<<type<<endl;
    newimage<<width<<" "<<height<<endl;
    newimage<<RGB<<endl;


    string red="",green="",blue="";
    int r=0,g=0,b=0;
    while (!image.eof())
    { 
        image>>red;
        image>>green;
        image>>blue;

        stringstream redstream(red);
        stringstream greenstream(green);
        stringstream bluestream(blue);

        redstream >>r;
        greenstream >>g;
        bluestream >>b;


        /*if (b+50 >=255)
        {
            b=255;

        }
        else{
            b=b+50;
        }*/

        // Convert to grayscale
    int gray = static_cast<int>
    (0.299 * r + 0.587 * g + 0.114 * b);

    r = g = b = gray;
        
        newimage<<r<<" "<<g<<" "<<b<<" "<<endl;

    }
    

    image.close();
    newimage.close();
    return 0;
}