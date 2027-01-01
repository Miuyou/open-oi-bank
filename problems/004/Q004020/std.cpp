#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        int k;
        long long p;
        scanf("%d%lld", &k, &p);
        int rank = k;
        long long root = 1, fa = 0, start = 2;
        for (int i = k - 1; i >= 0 && p != root; --i)
        {
            long long len = 1LL << i;
            if (p >= start + len)
                start += len;
            else
            {
                fa = root;
                root = start;
                rank = i;
                start = root + 1;
            }
        }
        printf("%lld %d\n", fa, rank);
    }
}
