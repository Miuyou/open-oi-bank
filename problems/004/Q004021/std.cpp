#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    pair<int, int> root[21] = {};
    for (int i = 1; i <= n; ++i)
    {
        int x, d = 0, k = 0;
        scanf("%d", &x);
        pair<int, int> u = {x, i};
        while (root[k].second)
        {
            if (root[k] < u)
            {
                u = root[k];
                ++d;
            }
            root[k] = {0, 0};
            ++k;
        }
        root[k] = u;
        printf("%d %d\n", u.second, d);
    }
}
