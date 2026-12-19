#include <iostream>
#include <raylib.h>
#include <fstream>
#include <string>
#include <cstdint>
#include <iomanip>
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;

const int BF_OFF_BITS = 138;
const string FILE_NAME = "flower.bmp";

const Color DEFAULT_COLOR_BUTTON = {100,100,100,255};

int height = 0;
int width = 0;

int influence_blue = 1;
int influence_red = 1;
int influence_green = 1;

float saturation_slider = 1;

int variance = 1;

class Button
{   
    public:
    string tag;
    int posX;
    int posY;
    int W;
    int H;
    bool isPressed;
    const char* text;
    Color color;
    
};

typedef struct pixel
{
    uint8_t blue;
    uint8_t red;
    uint8_t green;
    int brightness;
    
}pixel;

void ReadByteAsHex(unsigned int value)
{
    cout<<hex<<setfill('0')<<setw(2)<<value<<" ";
}

vector<vector<pixel>> ReadAndParse()
{   
    

    ifstream file(FILE_NAME, ios::binary);
    if(!file)
    {
        cerr<<"error reading image! \n";
        
    }

    char byte;


    int enume = 0;
    int i = 0;
    int enume_w = 0;
    int k = 0;

    int enume_k = 0;
    
    int pad;

    bool pad_pixels = false;
    int pad_pixels_c = 0;
    
    vector<vector<pixel>> image;
    vector<pixel> image_w;
    while(file.get(byte))
    {           
        
        if(enume >= 18 && enume <18+4)
        {   
            
            unsigned int value = static_cast<int>(static_cast<unsigned char>(byte));
            if(i == 0) width += value;
            else
            {
                width += value*(pow(256,i));
            }
            i++;
        }
        
        if(enume >= 22 && enume < 26)
        {
            unsigned int value = static_cast<int>(static_cast<unsigned char>(byte));
            if(enume_w == 0) height += value;
            else
            {
                height += value*(pow(256,enume_w));
            }
            enume_w++;
        }

        
        if(enume == 26)
        {
            image_w.resize(width);
            cout<<image_w.size();
            pad = (4 - (width * 3) % 4) % 4;
            
        }
        
        
        
        if(enume >= BF_OFF_BITS)
        {       
            byte+=variance;
            //each image_w comes with a padding buffer which is just a number of bytes that are just zeroes
            //so we need to know when to ignore those bytes and go to the next ones, thank god it's a constant
            //and i don't know why this code works, but it does.
            if(pad_pixels) 
            {
                pad_pixels_c++;
                if(pad_pixels_c > pad) 
                {
                    pad_pixels = false;
                    pad_pixels_c = 0;
                }
                else continue;
            }
            //read a channels 3 bytes using a enum to keep track of 
            //which rgb value we're on.
            unsigned int value = static_cast<int>(static_cast<unsigned char>(byte));
            if(k == 0){image_w[enume_k].blue = value;}
            else if(k == 1){image_w[enume_k].green = value;}
            else if(k == 2){image_w[enume_k].red = value;}

            k++;
            //if we reached the 3rd channel reset the enum and move
            //to the next byte.
            if(k == 3)
            {
                k=0;
                enume_k++;
                //if we reached the byte at index width, reset the enum
                //for the byte and push to the main image vector
                //then reset image_w with unitialized pixels
                if(enume_k == width)
                {   
                    enume_k = 0;
                    image.push_back(image_w);
                    fill(image_w.begin(),image_w.end(),pixel{});

                    pad_pixels = true;

                    //if we have reached the max size, then ignore
                    //any other byte we would have read and break
                    //out of the function.
                    if((int)image.size() == height) break;
                }
            }
            
        }
        
        
        enume++;
        
    }

    return image;
}

void LoadImageWindow(vector<vector<pixel>>& image)  
{
    for(int i = 0; i < height; i++)
    {
        for(int j = 0; j < width; j++)
        {   
            //start the drawing from the bottom left corner, not the top left corner.
            DrawPixel(j,height-i,(Color){image[i][j].red,image[i][j].green,image[i][j].blue,255});
            image[i][j].brightness = image[i][j].red+image[i][j].blue+image[i][j].green;
        }
    }
}

void EditImageSaturation(vector<vector<pixel>>& image, vector<Button>& buttons)
{   
    int n = buttons.size();
    for(int i = 0; i< n; i++)
    {   
        if(buttons[i].tag == "Sat+" && buttons[i].isPressed) 
        {
            
            saturation_slider+=0.1;
            buttons[i].isPressed = false;
        }
        else if(buttons[i].tag == "Sat-" && buttons[i].isPressed)
        {
            saturation_slider-=0.1;
            buttons[i].isPressed = false;
        } 

        else if(buttons[i].tag == "R" && buttons[i].isPressed) 
        {
            if(influence_red == 0) 
            {
                influence_red = 1;
                buttons[i].color = (Color){255,0,0,255};
                
            } 
            else 
            {
                influence_red = 0;
                buttons[i].color = DEFAULT_COLOR_BUTTON;
            }
                 
            buttons[i].isPressed = false;
        }

        else if(buttons[i].tag == "B" && buttons[i].isPressed) 
        {
            if(influence_blue == 0) 
            {
                influence_blue = 1;
                buttons[i].color = (Color){0,0,255,255};
            }
            else 
            {
                influence_blue = 0;
                buttons[i].color = DEFAULT_COLOR_BUTTON;
            }
                 
            buttons[i].isPressed = false;
        }

        else if(buttons[i].tag == "G" && buttons[i].isPressed) 
        {
            if(influence_green == 0)
            {
                influence_green = 1;
                buttons[i].color = (Color){0,255,0,255};
            } 
            else 
            {
                influence_green = 0;
                buttons[i].color = DEFAULT_COLOR_BUTTON;
            }
                 
            buttons[i].isPressed = false;
        }
        
        

    }
    for(int i = 0; i < height; i++)
    {
        for(int j = 0; j < width; j++)
        {   
            int c_grey = (image[i][j].red+image[i][j].blue+image[i][j].green)/3;

            DrawPixel(j,height-i,(Color){
            (int)(c_grey + (image[i][j].red-c_grey) * (saturation_slider*influence_red)),
            (int)(c_grey + (image[i][j].green-c_grey) * (saturation_slider*influence_green)),
            (int)(c_grey + (image[i][j].blue-c_grey) * (saturation_slider*influence_blue)),
            255});
            
        }
    }
}

void DrawButtons(vector<Button> buttons)
{   
    int n = buttons.size();
    for(int i = 0; i < n; i++)
    {
        DrawRectangle(buttons[i].posX, buttons[i].posY, buttons[i].W, buttons[i].H,buttons[i].color);
        DrawRectangleLines(buttons[i].posX, buttons[i].posY, buttons[i].W, buttons[i].H,(Color){0,0,0,255});

        DrawText(buttons[i].text,buttons[i].posX+(buttons[i].posX/buttons[i].posY),
        buttons[i].posY+(buttons[i].posX/buttons[i].posY),
        24,(Color){0,0,0,255});
    }
    
}

void CheckButtonsCollisions(vector<Button>& buttons)
{
    int n = buttons.size();
    
    Vector2 mouse_position;
    if(IsMouseButtonDown(MOUSE_BUTTON_LEFT))
    {
        mouse_position = GetMousePosition();

        for(int i = 0; i < n; i++)
        {
            if (buttons[i].posX < mouse_position.x && buttons[i].posX+buttons[i].W > mouse_position.x 
            && buttons[i].posY < mouse_position.y && buttons[i].posY+buttons[i].H > mouse_position.y)
            {
                buttons[i].isPressed = true;
            }
        }
    }
    
}

void reset(vector<vector<pixel>>& image, vector<Button>& buttons)
{   
    int n = buttons.size();
    for(int i = 0; i<n; i++)
    {
        if(buttons[i].tag == "Reset" && buttons[i].isPressed)
        {   
            variance = 1;
            cout<<"resetted";
            width = 0;
            height = 0;
            image = ReadAndParse();
            saturation_slider = 1;
            influence_blue = 1;
            influence_red = 1;
            influence_green = 1;
            buttons[i].isPressed = false;
        }
    }
}

void PixelSortImage(vector<vector<pixel>>& image, vector<Button>& buttons)
{   
    for(int o = 0; o<buttons.size(); o++)
    {
        if(buttons[o].tag == "PixelSort" && buttons[o].isPressed)
        {   
            
            vector<int> selected_r;

            //how many rows should be affected
            for(int p = 0; p <50; p++)
            {
                selected_r.push_back(GetRandomValue(0,height-1));
            }
                for(int i = 0; i <height; i++)
                {
                   
                        for(int k = 0; k <selected_r.size(); k++)
                        {
                            if(selected_r[k] == i)
                            {   
                                //enume to keep track where we put the brightest value
                                int enume = 0;
                                vector<int> bright_r;
                                for(int l = 0; l <width; l++)
                                {
                                    bright_r.push_back(image[i][l].brightness);
                                }
                                
                                
                                for(int m = 0; m < width; m++)
                                {           
                                    //getting the brightest pixel that not -1.
                                    int max_w = *max_element(bright_r.begin(),bright_r.end());
                                    if (max_w == -1)continue;

                                    for(int p = 0; p <width; p++)
                                    {
                                
                                        if(bright_r[p] == max_w)
                                        {   
                                            //put that pixel in front of the row, basically sort from highest to lowest, but in
                                            //the image itself, then make that max -1 so that it cannot be used as a max again

                                            //TODO: fix
                                            bright_r[p] = -1;
                                            image[i][enume].red = image[i][p].red;
                                            image[i][enume].green = image[i][p].green;
                                            image[i][enume].blue = image[i][p].blue;
                                            enume++;
                                        }
                                    }
                                }
                                enume = 0;
                            }
                        }
                    
                }
            
            buttons[o].isPressed = false;
        }
    }
    
}

void SquareShift(vector<vector<pixel>>& image, vector<Button>& buttons)
{   
    int width_height = 25;
   
    for(int o = 0; o<buttons.size(); o++)
    {
        if(buttons[o].tag == "SquareShift" && buttons[o].isPressed)
        {   
            for(int p = 0; p < 10; p++)
            {   
                //vector that contains 2 positions, one for x and y of the square we want to copy, and one for the position we want
                //to paste it to.
                vector<Vector2> posXY;

                posXY.push_back((Vector2){GetRandomValue(0+width_height,width-width_height),
                GetRandomValue(0+width_height,height-width_height)});

                posXY.push_back((Vector2){GetRandomValue(0+width_height,width-width_height),
                GetRandomValue(0+width_height,height-width_height)});
                
                //area of a square is n^2, so we iterate 2 times over width and height
                for(int k = 0; k < width_height; k++)
                {
                    for(int l = 0; l < width_height; l++)
                    {       
                            //then basically copy the square to the destination pixel by pixel   
                            image[posXY[1].y+l][posXY[1].x+k].red = image[posXY[0].y+l][posXY[0].x+k].red;
                            image[posXY[1].y+l][posXY[1].x+k].green = image[posXY[0].y+l][posXY[0].x+k].green;
                            image[posXY[1].y+l][posXY[1].x+k].blue = image[posXY[0].y+l][posXY[0].x+k].blue;

                            /*
                            DrawPixel(posXY[1].x+k,posXY[1].y+l,(Color){image[posXY[0].y+l][posXY[0].x+k].red,
                            image[posXY[0].y+l][posXY[0].x+k].blue,
                            image[posXY[0].y+l][posXY[0].x+k].green,
                            255}
                            
                        );
                        */
                    }
                }
            }
            buttons[o].isPressed = false;
            
        }
    }
}

void ColumnShift(vector<vector<pixel>>& image, vector<Button>& buttons)
{   
   
    for(int o = 0; o<buttons.size(); o++)
    {
        if(buttons[o].tag == "ColumnShift" && buttons[o].isPressed)
        {       
            
            for(int p = 0; p < 10; p++)
            {   
                
                int selected_c= (GetRandomValue(0,width-1));

                int paste_c = (GetRandomValue(0,width-1));

                for(int i = 0; i < height; i++)
                {
                    image[i][paste_c].red = image[i][selected_c].red;
                    image[i][paste_c].blue = image[i][selected_c].blue;
                    image[i][paste_c].green = image[i][selected_c].green;
                }

            }
            buttons[o].isPressed = false;
        }
    }   
}

void EditVariance(vector<vector<pixel>>& image, vector<Button>& buttons)
{
    for(int o = 0; o<buttons.size(); o++)
    {
        if(buttons[o].tag == "Variance++" && buttons[o].isPressed)
        {   
            cout<<"pressed!";
            variance+=10;
            width = 0;
            height = 0;
            image = ReadAndParse();
            buttons[o].isPressed = false;

        }
        
    }
}

void ZoomInImage(vector<vector<pixel>>& image)
{       
    int zoom = 4;
    int square = 50;
    Vector2 mouse_position;
    if(IsMouseButtonDown(MOUSE_BUTTON_LEFT))
    {
        mouse_position = GetMousePosition();

        for(int i = 0; i < square; i++)
        {
            for(int j = 0; j < square; j++)
            {   
                
                DrawPixel(width+400-square*2+j+j, height-square*2+i+i, (Color){image[mouse_position.x+j][mouse_position.y+i].red,
                image[mouse_position.x+j][mouse_position.y+i].green,
                image[mouse_position.x+j][mouse_position.y+i].blue,
                255});
                DrawPixel(width+400-square*2+j+1+j, height-square*2+i+i, (Color){image[mouse_position.x+j][mouse_position.y+i].red,
                image[mouse_position.x+j][mouse_position.y+i].green,
                image[mouse_position.x+j][mouse_position.y+i].blue,
                255});
                DrawPixel(width+400-square*2+j+j, height-square*2+i+1+i, (Color){image[mouse_position.x+j][mouse_position.y+i].red,
                image[mouse_position.x+j][mouse_position.y+i].green,
                image[mouse_position.x+j][mouse_position.y+i].blue,
                255});
                DrawPixel(width+400-square*2+j+1+j, height-square*2+i+1+i, (Color){image[mouse_position.x+j][mouse_position.y+i].red,
                image[mouse_position.x+j][mouse_position.y+i].green,
                image[mouse_position.x+j][mouse_position.y+i].blue,
                255});
            }
        }
    }
}

int main()
{   
    vector<vector<pixel>> image = ReadAndParse();
    
    InitWindow(width+400,height,"Image Glitcher");
    SetTargetFPS(60);

    vector<Button> buttons;
    
    buttons.push_back({"Sat+",width+100, 100, 100,50,false,"+",DEFAULT_COLOR_BUTTON});
    buttons.push_back({"Sat-",width+200, 100, 100,50,false,"-",DEFAULT_COLOR_BUTTON});
    buttons.push_back({"Reset",width, 300, 100,50,false,"reset",DEFAULT_COLOR_BUTTON});
    buttons.push_back({"PixelSort",width+200, 300, 150,50,false,"Pixel sort",DEFAULT_COLOR_BUTTON});
    buttons.push_back({"SquareShift",width+200, 350, 150,50,false,"Square Shift",DEFAULT_COLOR_BUTTON});
    buttons.push_back({"ColumnShift",width+200, 400, 150,50,false,"Column Shift",DEFAULT_COLOR_BUTTON});
    buttons.push_back({"Variance++",width+200, 450, 150,50,false,"Variance++",DEFAULT_COLOR_BUTTON});

    buttons.push_back({"R",width+100, 150, 50,50,false,"Red",(Color){255,0,0,255}});
    buttons.push_back({"G",width+200, 150, 50,50,false,"Green",(Color){0,255,0,255}});
    buttons.push_back({"B",width+300, 150, 50,50,false,"Blue",(Color){0,0,255,255}});
    

    cout<<width<<" "<<height;

    while(!WindowShouldClose())
    {
        BeginDrawing();
            DrawText("Image glitcher in C++ using raylib!",width,0,24,(Color){0,0,0,255});
            ClearBackground(RAYWHITE);
            LoadImageWindow(image);

            DrawButtons(buttons);

            CheckButtonsCollisions(buttons);

            EditImageSaturation(image,buttons);

            reset(image,buttons);

            PixelSortImage(image,buttons);

            SquareShift(image,buttons);

            ColumnShift(image,buttons);

            EditVariance(image,buttons);
            
            ZoomInImage(image);
            
        EndDrawing();
    }
    CloseWindow();
}