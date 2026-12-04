
#include <stdio.h>

#define MAX 20          /* max rows/cols of the image */
#define MAXSP 401       /* max triplets (MAX*MAX + 1 header) */

int img[MAX][MAX];      /* full image */
int sp[MAXSP][3];       /* sparse form */
int rows = 0, cols = 0;
int created = 0;

/* read the image from the user */
void readImage()
{
    int i, j;               

    printf("Enter rows (1-%d): ", MAX);
    scanf("%d", &rows);
    printf("Enter columns (1-%d): ", MAX);
    scanf("%d", &cols);

    if (rows < 1 || rows > MAX || cols < 1 || cols > MAX)
    {
        printf("Invalid size!\n");
        created = 0;
        return;
    }

    printf("Enter pixel values (0-255):\n");
    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < cols; j++)
        {
            scanf("%d", &img[i][j]);
            if (img[i][j] < 0 || img[i][j] > 255)
                img[i][j] = 0;
        }
    }
    created = 1;
}

/* load a ready-made sample image */
void loadSample()
{
    int i, j;
    rows = 6;
    cols = 8;

    for (i = 0; i < rows; i++)
        for (j = 0; j < cols; j++)
            img[i][j] = 0;

    img[1][2] = 255;
    img[1][5] = 255;
    img[3][1] = 128;
    img[3][6] = 128;
    img[4][2] = 128;
    img[4][3] = 128;
    img[4][4] = 128;
    img[4][5] = 128;

    created = 1;
    printf("Sample image loaded.\n");
}

/* convert full image into sparse (triplet) form */
void makeSparse()
{
    int i, j, k = 1;

    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < cols; j++)
        {
            if (img[i][j] != 0)
            {
                sp[k][0] = i;
                sp[k][1] = j;
                sp[k][2] = img[i][j];
                k++;
            }
        }
    }
    sp[0][0] = rows;
    sp[0][1] = cols;
    sp[0][2] = k - 1;
}

/* show full image */
void showImage()
{
    int i, j;
    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < cols; j++)
            printf("%4d", img[i][j]);
        printf("\n");
    }
}

/* show sparse table */
void showSparse()
{
    int i;
    printf("\n Row  Col  Value\n");
    printf("-----------------\n");
    for (i = 0; i <= sp[0][2]; i++)
        printf("%4d %4d %5d\n", sp[i][0], sp[i][1], sp[i][2]);
}

/* transpose the sparse matrix: swap row and col of every triplet,
   keeping the result in row-wise order */
void transposeSparse()
{
    int t[MAXSP][3];
    int i, c, k = 1;

    t[0][0] = sp[0][1];     /* new rows = old cols */
    t[0][1] = sp[0][0];     /* new cols = old rows */
    t[0][2] = sp[0][2];

    /* go column by column of the old matrix */
    for (c = 0; c < sp[0][1]; c++)
    {
        for (i = 1; i <= sp[0][2]; i++)
        {
            if (sp[i][1] == c)
            {
                t[k][0] = sp[i][1];
                t[k][1] = sp[i][0];
                t[k][2] = sp[i][2];
                k++;
            }
        }
    }

    /* copy result back into sp */
    for (i = 0; i <= t[0][2]; i++)
    {
        sp[i][0] = t[i][0];
        sp[i][1] = t[i][1];
        sp[i][2] = t[i][2];
    }

    /* rebuild the full image from the transposed sparse form */
    rows = sp[0][0];
    cols = sp[0][1];
    {
        int r, cc;
        for (r = 0; r < rows; r++)
            for (cc = 0; cc < cols; cc++)
                img[r][cc] = 0;
    }
    for (i = 1; i <= sp[0][2]; i++)
        img[sp[i][0]][sp[i][1]] = sp[i][2];
}

/* storage comparison */
void showStats()
{
    int total = rows * cols;
    int nz = sp[0][2];
    int sparseSize = (nz + 1) * 3;

    printf("\nImage size          : %d x %d (%d pixels)\n", rows, cols, total);
    printf("Non-zero pixels     : %d\n", nz);
    printf("Zero pixels         : %d\n", total - nz);
    printf("Normal array stores : %d values\n", total);
    printf("Sparse form stores  : %d values\n", sparseSize);

    if (sparseSize < total)
        printf("Memory saved        : %d values\n", total - sparseSize);
    else
        printf("Sparse form is not smaller for this image.\n");
}

int main()
{
    int choice;

    do
    {
        printf("\n===== Sparse Image Data Representation System =====\n");
        printf("1. Enter image\n");
        printf("2. Load sample image\n");
        printf("3. Show normal image\n");
        printf("4. Show sparse representation\n");
        printf("5. Transpose image (using sparse matrix)\n");
        printf("6. Show storage statistics\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice >= 3 && choice <= 6 && created == 0)
        {
            printf("Please create or load an image first!\n");
            continue;
        }

        switch (choice)
        {
        case 1:
            readImage();
            if (created)
                makeSparse();
            break;
        case 2:
            loadSample();
            makeSparse();
            break;
        case 3:
            printf("\nNormal image:\n");
            showImage();
            break;
        case 4:
            showSparse();
            break;
        case 5:
            transposeSparse();
            printf("\nTransposed sparse matrix:\n");
            showSparse();
            printf("\nTransposed image:\n");
            showImage();
            break;
        case 6:
            showStats();
            break;
        case 0:
            printf("Goodbye!\n");
            break;
        default:
            printf("Invalid choice!\n");
        }
    } while (choice != 0);

    return 0;
}
