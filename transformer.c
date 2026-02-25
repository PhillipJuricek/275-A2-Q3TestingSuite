#include <stdio.h>
#include <stdlib.h>

struct pixel {
	int r;
	int g;
	int b;
};



void imageRead(int x, int y,struct pixel *image) {
	int len = x*y;

	for (int i = 0; i < len; ++i) {
		scanf("%d %d %d", &image[i].r, &image[i].g, &image[i].b);
	}
	
}

void imageSep(struct pixel *image, int imLen) {
	for (int i = 0; i < imLen; ++i) {
		int oldR = image[i].r;
		int oldG = image[i].g;
		int oldB = image[i].b;

		int newR = (int)(oldR*0.393 + oldG*0.769 + oldB*0.189);
		int newG = (int)(oldR*0.349 + oldG*0.686 + oldB*0.168);
		int newB = (int)(oldR*0.272 + oldG*0.534 + oldB*0.131);

		if (newR > 255) newR = 255;
		if (newG > 255) newG = 255;
		if (newB > 255) newB = 255;

		image[i].r = newR;
		image[i].g = newG;
		image[i].b = newB;
	}
}

void imageFlip(struct pixel *image, int width, int height) {
	for (int i = 0; i < height; ++i) {
		for (int j = 0; j < width / 2; ++j) {
			int rightIndex = i*width + (width - 1 - j);
			int leftIndex = i*width + j;
			struct pixel temp = image[leftIndex];
			image[leftIndex] = image[rightIndex];
			image[rightIndex] = temp;
		}
	}
}

void imagePrint(struct pixel *image,int width, int height, int max) {

	printf("P3\n");
	printf("%d %d\n", width, height);
	printf("%d\n", max);

	for (int i = 0; i < height; ++i) {
		for (int j = 0; j < width; ++j) {
			int index = i*width + j;

			printf("%d %d %d ",image[index].r, image[index].g, image[index].b);
	}
		printf("\n");
	}
}

int main(int argc, char *argv[]) {
	int width, height, max;
	char format[3];


	scanf("%2s", format);
	scanf("%d %d", &width, &height);
	scanf("%d\n", &max);

	struct pixel *image = malloc(width*height*sizeof(struct pixel));

	if (image == NULL) {return 1;}

	imageRead(width, height, image);

	for (int i =1; i < argc; ++i) {
		if (argv[i][0] == '-' &&
			argv[i][1] == 's' &&
			argv[i][2] == '\0') {
	imageSep(image, width*height);
	} 
	
	else if (argv[i][0] == '-' &&
			argv[i][1] == 'f' &&
			argv[i][2] == '\0') {
	imageFlip(image, width, height);
	}
	else {
		fprintf(stderr, "Usage: %s [-f] [-s]\n", argv[0]);
		return 1;
		}
	}
	imagePrint(image, width, height, max);
	free(image);
	return 0;

	
}

