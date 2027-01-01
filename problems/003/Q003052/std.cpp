#include <bits/stdc++.h>
using namespace std;
int main()
{
    int p, q;
    scanf("%d%d", &p, &q);
    while (q--)
    {
        int a;
        scanf("%d", &a);
        printf("%d\n", a % 2 ? 1 : p - 1);
    }
}
