#include <stdio.h>
#include <stdlib.h>
struct PDFheader{
    char name [8];

};
struct OBJinfo{
    int objID;
    int OFFset;
    char info [4];
};

struct PDFtrailer{
    int total;
    int root;
    int start;
};

int main(){

    void *ptr = malloc(sizeof(struct PDFtrailer));
    struct  PDFheader *hptr = (struct PDFheader*)ptr;
    struct  PDFtrailer *tptr = (struct PDFtrailer*)ptr;
    struct  OBJinfo *optr = (struct OBJinfo*)ptr;
    
    FILE *fh = fopen("CV.pdf", "rb");

    if(fh !=NULL){
        printf("___PDF Layout Analasis___\n");

        fread(ptr, sizeof(struct PDFheader),1, fh);
        printf("-Header name: %s\n",hptr->name);

        fseek(fh, 30, SEEK_SET);
        fread(ptr, sizeof(struct OBJinfo),1, fh);

        printf("___Object Info___\n");
        printf("-Object ID: %d\n",optr->objID);
        printf("-Object OFFset: %d\n",optr->OFFset);
        printf("-Extra Info: %c%c%c%c\n",optr->info[0],optr->info[1],optr->info[2],optr->info[3]);

        fseek(fh, -sizeof(struct PDFtrailer),SEEK_END);
        fread(ptr, sizeof(struct PDFtrailer),1, fh);
        printf("___Trailer Info___\n");
        printf("-Total Objects: %d\n",tptr->total);
        printf("-Root ID: %d\n",tptr->root);
        printf("-Start Xref: %d\n",tptr->start);

        fclose(fh);

    }
    else {
        printf("ERROR\n");
    }
    free(ptr);
    return 0;
}