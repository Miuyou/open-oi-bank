#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int a[N], st[N];
int main()
{
    int n, top = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        while (top && a[st[top]] > 0 && a[i] < 0)
        {
            int j = st[top];
            if (a[j] > -a[i])
            {
                a[j]--;
                a[i] = 0;
            }
            else
            {
                if (a[j] == -a[i])
                    a[i] = 0;
                else
                    a[i]++;
                a[j] = 0;
                top--;
            }
        }
        if (a[i])
            st[++top] = i;
    }
    for (int i = 1; i <= n; ++i)
        printf("%d%c", a[i], i == n ? '\n' : ' ');
}
