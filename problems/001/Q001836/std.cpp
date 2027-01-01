#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
char a[N], st[N];
int main()
{
    int n, top = 0;
    long long s;
    cin >> n >> s >> a;
    for (int i = 0; i < n; ++i)
    {
        if (a[i] == 'S')
        {
            if (top)
                st[top] = st[top] == 'L' ? 'R' : 'L';
            else if (s > 1)
                s ^= 1;
        }
        else if (a[i] != 'U')
            st[++top] = a[i];
        else if (top)
            top--;
        else if (s > 1)
            s /= 2;
    }
    for (int i = 1; i <= top; ++i)
        s = s * 2 + (st[i] == 'R');
    cout << s;
}
