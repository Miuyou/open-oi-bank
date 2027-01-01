#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        int a, m;
        scanf("%d%d", &a, &m);
        printf("%d\n", gcd(a, m) == 1);
    }
}
