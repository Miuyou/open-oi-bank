#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int a[N], ed[N];
int main()
{
    string s;
    cin >> s;
    int n = s.size(), top = 0;
    for (int i = n; i >= 1; --i)
    {
        char c = s[i - 1];
        int k = 0;
        if (c == '!')
            k = 1;
        if (c == '+')
            k = 2;
        if (c == '?')
            k = 3;
        ed[i] = i;
        while (k--)
            ed[i] = a[top--];
        a[++top] = ed[i];
    }
    int q;
    cin >> q;
    while (q--)
    {
        int p;
        scanf("%d", &p);
        printf("%d\n", ed[p]);
    }
}
