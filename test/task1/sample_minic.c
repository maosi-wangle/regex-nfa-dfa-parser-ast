int arr[5];

void main(void)
{
    int i;
    int sum;
    float result;
    
    sum = 0;
    for (i = 0; i < 5; i = i + 1)
    {
        arr[i] = i * 2;
        sum = sum + arr[i];
    }
    
    result = 3.14 * 2.0;
    i = add(sum, 10);
    i = max(i, 100);
}
