#include <stdio.h>
#include <stdlib.h> 
#include <strings.h>
#include <math.h> 
#include "lodepng.h" 

unsigned char* load_png(const char* filename, unsigned int* width, unsigned int* height) 
{
  unsigned char* image = NULL; 
  int error = lodepng_decode32_file(&image, width, height, filename);
  if(error != 0) {
    printf("error %u: %s\n", error, lodepng_error_text(error)); 
  }
  return (image);
}

void write_png(const char* filename, const unsigned char* image, unsigned width, unsigned height)
{
  unsigned char* png;
  long unsigned int pngsize;
  int error = lodepng_encode32(&png, &pngsize, image, width, height);
  if(error == 0) {
      lodepng_save_file(png, pngsize, filename);
  } else { 
    printf("error %u: %s\n", error, lodepng_error_text(error));
  }
  free(png);
}

void rgba_to_gray(unsigned char* rgba, unsigned char* gray, int width, int height)
{
    int i;
    int n = width * height;
    for(i = 0; i < n; i++)
    {
        int r = rgba[i*4];
        int g = rgba[i*4+1];
        int b = rgba[i*4+2];
        gray[i] = (r + g + b) / 3;
    }
}

void contrast(unsigned char *col, int bw_size)
{ 
    int i; 
    for(i=0; i < bw_size; i++)
    {
        if(col[i] < 55)
        col[i] = 0; 
        if(col[i] > 195)
        col[i] = 255;
    } 
    return; 
} 

void Gauss_blur(unsigned char *col, unsigned char *blr_pic, int width, int height)
{ 
    int i, j; 
    for(i=1; i < height-1; i++) 
        for(j=1; j < width-1; j++)
        { 
            blr_pic[width*i+j] = 0.084*col[width*i+j] + 0.084*col[width*(i+1)+j] + 0.084*col[width*(i-1)+j]; 
            blr_pic[width*i+j] = blr_pic[width*i+j] + 0.084*col[width*i+(j+1)] + 0.084*col[width*i+(j-1)]; 
            blr_pic[width*i+j] = blr_pic[width*i+j] + 0.063*col[width*(i+1)+(j+1)] + 0.063*col[width*(i+1)+(j-1)]; 
            blr_pic[width*i+j] = blr_pic[width*i+j] + 0.063*col[width*(i-1)+(j+1)] + 0.063*col[width*(i-1)+(j-1)]; 
        } 
   return; 
} 

void threshold(unsigned char* gray, unsigned char* bin, int width, int height, int thresh)
{
    int i;
    int n = width * height;
    for(i = 0; i < n; i++)
    {
        if(gray[i] >= thresh)
            bin[i] = 255;
        else
            bin[i] = 0;
    }
}

int count_tankers(unsigned char* bin, int width, int height, int min_size)
{
    int i, j;
    int count = 0;

    for(i = 1; i < height-1; i++)
    {
        for(j = 1; j < width-1; j++)
        {
            if(bin[width*i+j] == 255)
            {
                int blob_size = 0;
                int di, dj;
                for(di = -1; di <= 1; di++)
                    for(dj = -1; dj <= 1; dj++)
                        if(bin[width*(i+di)+(j+dj)] == 255)
                            blob_size++;

                if(blob_size >= min_size)
                {
                    count++;
                    bin[width*i+j] = 128;
                }
            }
        }
    }
    return count;
}

void color(unsigned char *blr_pic, unsigned char *res, int size)
{ 
  int i;
    for(i=1;i<size;i++) 
    { 
        res[i*4]=40+blr_pic[i]+0.35*blr_pic[i-1]; 
        res[i*4+1]=65+blr_pic[i]; 
        res[i*4+2]=170+blr_pic[i]; 
        res[i*4+3]=255; 
    } 
    return; 
} 
  
int main() 
{ 
    const char* filename = "strait.png"; 
    unsigned int width, height;
    int size;
    int bw_size;
    
    unsigned char* picture = load_png(filename, &width, &height); 
    if (picture == NULL)
    { 
        printf("Problem reading picture from the file %s. Error.\n", filename); 
        return -1; 
    } 

    size = width * height * 4;
    bw_size = width * height;
    
    unsigned char* bw_pic = (unsigned char*)malloc(bw_size*sizeof(unsigned char)); 
    unsigned char* blr_pic = (unsigned char*)malloc(bw_size*sizeof(unsigned char)); 
    unsigned char* bin_pic = (unsigned char*)malloc(bw_size*sizeof(unsigned char));
    unsigned char* finish = (unsigned char*)malloc(size*sizeof(unsigned char)); 

    rgba_to_gray(picture, bw_pic, width, height);
    write_png("gray.png", picture, width, height);

    contrast(bw_pic, bw_size); 
    write_png("contrast.png", picture, width, height);
    
    Gauss_blur(bw_pic, blr_pic, width, height); 
    write_png("gauss.png", picture, width, height);

    threshold(blr_pic, bin_pic, width, height, 200);
    write_png("binary.png", picture, width, height);

    int tankers = count_tankers(bin_pic, width, height, 3);
    printf("tankers found: %d\n", tankers);

    color(blr_pic, finish, bw_size); 
    write_png("picture_out.png", finish, width, height); 
    
    free(bw_pic); 
    free(blr_pic); 
    free(bin_pic);
    free(finish); 
    free(picture); 
    
    return 0; 
}
