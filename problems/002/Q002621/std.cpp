#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int a[N];
int main()
{
    int q, n = 0;
    cin >> q;
    while (q--)
    {
        int op, p;
        scanf("%d", &op);
        if (op == 1)
        {
            p = ++n;
            scanf("%d", &a[p]);
            while (p > 1 && a[p] > a[p / 2])
            {
                swap(a[p], a[p / 2]);
                p /= 2;
            }
        }
        else
        {
            if (n <= 1)
            {
                n = 0;
                puts("0 0");
                continue;
            }
            a[1] = a[n--];
            p = 1;
            while (p * 2 <= n)
            {
                int j = p * 2;
                if (j < n && a[j + 1] > a[j])
                    j++;
                if (a[p] >= a[j])
                    break;
                swap(a[p], a[j]);
                p = j;
            }
        }
        printf("%d %d\n", p, a[1]);
    }
}
