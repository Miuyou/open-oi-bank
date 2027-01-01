#include <bits/stdc++.h>
using namespace std;
int a[500010], b[500010];
int main()
{
    int q, l = 0, r = 0;
    scanf("%d", &q);
    while (q--)
    {
        int op;
        scanf("%d", &op);
        if (op == 1)
            scanf("%d", &a[++l]);
        else
        {
            int cnt = 0;
            if (!r)
            {
                cnt = l;
                while (l)
                    b[++r] = a[l--];
            }
            printf("%d %d\n", r ? b[r] : 0, cnt);
            if (r && op == 3)
                r--;
        }
    }
}
