#include <bits/stdc++.h>
using namespace std;
const int N = 2010;
char a[N][N];
int p[N];
int main()
{
    int n;
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
        scanf("%s", a[i] + 1);
    for (int i = 1; i <= n; ++i)
    {
        int j = 1;
        while (j < i && a[i][p[j]] == 'L')
            ++j;
        for (int k = i; k > j; --k)
            p[k] = p[k - 1];
        p[j] = i;
    }
    for (int i = 1; i <= n; ++i)
        printf("%d%c", p[i], i == n ? '\n' : ' ');
}
