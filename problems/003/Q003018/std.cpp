#include <bits/stdc++.h>
using namespace std;
int best = -1, ans;
void update(int x, int v)
{
    if (v > best || (v == best && x < ans))
    {
        ans = x;
        best = v;
    }
}
int main()
{
    int n, p;
    scanf("%d%d", &n, &p);
    map<int, long long> sum;
    long long all = 0;
    for (int i = 1; i <= n; ++i)
    {
        int a, w;
        scanf("%d%d", &a, &w);
        sum[(a % p + p) % p] += w;
        all += w;
    }
    int gap = 0;
    for (auto [x, v] : sum)
    {
        update(x, (all - v) % p);
        if (x == gap)
            ++gap;
    }
    if (gap < p)
        update(gap, all % p);
    printf("%d %d\n", best, ans);
}
