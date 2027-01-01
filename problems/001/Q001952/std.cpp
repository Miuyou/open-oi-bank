#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
bool mark[N];
int a[N], tot;
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 2; i <= n / i; ++i)
    {
        if (mark[i])
            continue;
        for (int j = i * i; j <= n; j += i)
        {
            if (mark[j])
                continue;
            mark[j] = true;
            a[++tot] = j;
        }
    }
    while (q--)
    {
        int k;
        scanf("%d", &k);
        printf("%d\n", k <= tot ? a[k] : -1);
    }
}
