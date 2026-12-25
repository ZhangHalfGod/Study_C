#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

static void change_target(void)
{
    int a = 10, b = 20;
    int *p = &a;
    int **pp = &p;

    puts("[1] Objects and addresses");
    printf("a = %d, &a = %p, &b = %p\n", a, (void *)&a, (void *)&b);
    printf("p = %p, *p = %d, &p = %p\n", (void *)p, *p, (void *)&p);
    printf("pp = %p, *pp = %p, **pp = %d, &pp = %p\n",
           (void *)pp, (void *)*pp, **pp, (void *)&pp);

    **pp = 50;
    assert(a == 50 && b == 20 && p == &a && pp == &p);
    printf("[2] **pp = 50: a=%d b=%d p=%p pp=%p\n", a, b, (void *)p, (void *)pp);

    *pp = &b;
    assert(a == 50 && b == 20 && p == &b && pp == &p && **pp == 20);
    printf("[3] *pp = &b: a=%d b=%d p=%p pp=%p **pp=%d\n",
           a, b, (void *)p, (void *)pp, **pp);
}

static void pointer_array(void)
{
    char *arr[] = {"Linux", "VFN28", "AI100"};
    char **ptr = arr;

    puts("[4A] Address arithmetic");
    printf("sizeof *ptr = %zu, sizeof **ptr = %zu\n", sizeof *ptr, sizeof **ptr);
    printf("ptr, ptr+1, ptr+2: %p %p %p\n",
           (void *)ptr, (void *)(ptr + 1), (void *)(ptr + 2));
    printf("*ptr, *ptr+1, *ptr+2: %p %p %p\n",
           (void *)*ptr, (void *)(*ptr + 1), (void *)(*ptr + 2));
    printf("*(ptr+1), *(ptr+1)+2: %p %p\n",
           (void *)*(ptr + 1), (void *)(*(ptr + 1) + 2));
    assert(*(ptr + 1) + 2 == &arr[1][2]);

    puts("[4B] Output");
    printf("%s\n", *ptr);
    printf("%s\n", *(ptr + 1));
    printf("%c\n", **ptr);
    printf("%c\n", *(*(ptr + 1) + 2));
    printf("%c\n", ptr[2][1]);
}

// 调用者传入空指针变量的地址，成功后由调用者释放缓冲区。
static int create_buffer(char **out)
{
    if (out == NULL || *out != NULL)
        return 0;
    *out = malloc(1024);
    return *out != NULL;
}

int main(int argc, char **argv)
{
    char *data = NULL;
    change_target();
    pointer_array();

    puts("[argv]");
    for (int i = 0; i < argc; ++i)
        printf("argv[%d] = %s\n", i, argv[i]);
    assert(argv[argc] == NULL);

    if (!create_buffer(&data)) {
        fputs("Buffer allocation failed\n", stderr);
        return EXIT_FAILURE;
    }
    data[0] = 'C';
    data[1] = '\0';
    printf("[buffer] data = %s\n", data);
    free(data);
    return EXIT_SUCCESS;
}
