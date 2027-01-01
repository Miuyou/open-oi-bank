#include <bits/stdc++.h>
using namespace std;
int tick;

int pressA()
{
    static int last = 0;
    int gap = last ? tick - last : 0;
    last = tick;
    return gap;
}
int pressB()
{
    static int last = 0;
    int gap = last ? tick - last : 0;
    last = tick;
    return gap;
}
int main()
{
    int n;
    cin >> n;
    for (tick = 1; tick <= n; ++tick)
    {
        char c;
        cin >> c;
        cout << (c == 'A' ? pressA() : pressB()) << ' ';
    }
}
