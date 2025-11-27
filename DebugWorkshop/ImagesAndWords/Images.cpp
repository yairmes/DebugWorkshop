#include <iostream>
#include <fstream>
#include <stdint.h>

#include <stdlib.h>		// srand, rand
#include <time.h>

//#pragma pack(push, 1)
//struct ImageHeader
//{
//	char signature[4];
//	uint16_t width;
//	uint16_t height;
//	unsigned short mode;
//};
//#pragma pack(pop)

struct ImageHeader
{
	char signature[4];
	uint16_t width;
	uint16_t height;
	unsigned short mode;
};

struct Image
{
	ImageHeader header;
	char* data;
};

bool WriteImage(Image* img, const char* filename)
{
	std::ofstream os(filename, std::ifstream::binary);
	if (!os)
		return false;

	// write header first
	os.write((char*)&img->header, sizeof(ImageHeader));

	// calculate image size
	uint16_t imgsize = img->header.width * img->header.height;

	// write image content
	os.write(img->data, imgsize);

	return true;
}



//Image* ReadImage(const char* filename)
//{
//	std::ifstream is(filename, std::ifstream::binary);
//	if (!is)
//		return nullptr;
//
//	Image* img = new Image();
//
//	// --- read header ---
//	is.read((char*)&img->header, sizeof(ImageHeader));
//	if (!is)  // header too short / read error
//	{
//		delete img;
//		return nullptr;
//	}
//
// 
//	 --- validate signature ---
//	if (memcmp(img->header.signature, "MAGI", 4) != 0)
//	{
//		delete img;
//		return nullptr;
//	}
//
//	 --- validate dimensions ---
//	if (img->header.width == 0 || img->header.height == 0)
//	{
//		delete img;
//		return nullptr;
//	}
//
//	 calculate size safely (use 32-bit)
//	uint32_t imgsize = (uint32_t)img->header.width * img->header.height;
//
//	 sanity limit to avoid crazy corrupted sizes
//	if (imgsize > 200000000)   // 200MB max, לדוגמה
//	{
//		delete img;
//		return nullptr;
//	}
//
//	img->data = new char[imgsize];
//	if (!img->data)
//	{
//		delete img;
//		return nullptr;
//	}
//
//	 --- read image rows ---
//	char* rowbuf = new char[img->header.width];
//
//	for (uint16_t y = 0; y < img->header.height; y++)
//	{
//		is.read(rowbuf, img->header.width);
//
//		if (!is) // file shorter than expected
//		{
//			delete[] rowbuf;
//			delete[] img->data;
//			delete img;
//			return nullptr;
//		}
//
//		memcpy(img->data + (y * img->header.width), rowbuf, img->header.width);
//	}
//
//	delete[] rowbuf;
//	return img;
//}

Image *ReadImage(const char* filename)
{
	std::ifstream is(filename, std::ifstream::binary);
	if (!is)
		return nullptr;

	Image* img = new Image();

	// read header first
	is.read((char*)&img->header, sizeof(ImageHeader));
	if (!is)  // header too short / read error
	{
		delete img;
		return nullptr;
	}

	if (memcmp(img->header.signature, "MAGI", 4) != 0)
	{
		delete img;
		return nullptr;
	}

	if (img->header.width == 0 || img->header.height == 0)
	{
		delete img;
		return nullptr;
	}

	//calculate size safely (use 32-bit)
	uint32_t imgsize = (uint32_t)img->header.width * img->header.height;

	img->data = new char[imgsize];
	if (!img->data)
	{
		delete img;
		return nullptr;
	}

	char* tmpbuff = new char[img->header.width];
	for (int i = 0; i < img->header.height; i++)
	{
		is.read(tmpbuff, img->header.width);
		memcpy(img->data + (i * img->header.width), tmpbuff, img->header.width);
	}
	return img;
}

void FreeImage(Image* img)
{
	if (!img) 
		return;
	delete[] img->data;
	delete img;
}

Image *GenerateDummyImage(uint16_t width, uint16_t height)
{
	Image* img = new Image();

	// create image header
	memcpy(img->header.signature, "MAGI", 4);
	img->header.width = width;
	img->header.height = height;
	img->header.mode = 1;

	// calculate image size
	uint16_t imgsize = img->header.width * img->header.height;
	img->data = new char[imgsize];

	// generate dummy content
	srand((unsigned int)time(0));
	char* pos = img->data;
	for (int i = 0; i < imgsize; i++)
		*pos++ = rand() % 255;

	return img;
}

int main()
{
	Image *im = ReadImage("img2.magi");
	FreeImage(im);

	return 0;
}
