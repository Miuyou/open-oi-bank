#include <bits/stdc++.h>
using namespace std;
const int N = 400000 + 10;
int len[N];
map<long long, int> pos;
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        scanf("%lld", &x);
        int p = (x % m + m) % m;
        int &t = pos[x];
        if (!t)
        {
            printf("0 %d\n", len[p]);
            t = ++len[p];
        }
        else
            printf("1 %d\n", len[p] - t + 1);
    }
}
