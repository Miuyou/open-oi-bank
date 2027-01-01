#include <bits/stdc++.h>
using namespace std;
int a[605][605];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
            scanf("%d", &a[i][j]);
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j < i; ++j)
        {
            if ((a[i][j] + a[j][i]) % 2)
            {
                puts("NO");
                return 0;
            }
        }
    }
    puts("YES");
    for (int k : {1, -1})
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j)
                printf("%d%c", (a[i][j] + k * a[j][i]) / 2, j == n ? '\n' : ' ');
}
