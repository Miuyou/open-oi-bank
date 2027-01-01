#include <bits/stdc++.h>
using namespace std;
void work(string &s, int l, int n)
{
    if (n % 2)
        return;
    int h = n / 2;
    work(s, l, h);
    work(s, l + h, h);
    if (s.compare(l, h, s, l + h, h) > 0)
    {
        for (int i = 0; i < h; ++i)
            swap(s[l + i], s[l + h + i]);
    }
}
int main()
{
    string a, b;
    cin >> a >> b;
    work(a, 0, a.size());
    work(b, 0, b.size());
    if (a != b)
        cout << "No";
    else
        cout << "Yes\n"
             << a;
}
