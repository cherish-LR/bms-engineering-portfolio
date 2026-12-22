# 持续过流计时示例

这个 C11 练习用人工构造的时间戳和布尔信号验证持续超限的判定。它在普通电脑上运行，不需要接电池或开发板。测试里的 1000 ms 是演示参数，输出仅表示当前模拟输入满足计时条件。

## 计时规则

- 首个有效超限样本开始计时，连续超限到 999 ms 时返回假。到 1000 ms 或之后的首个有效超限样本才返回真。
- 恢复正常或收到无效样本时清除计时和输出。再次超限时从头计时。
- 每个实例保存自己的状态。时间戳采用 `uint32_t` 毫秒计数，允许回绕。调用方按采样先后顺序提供时间戳，从首次超限到首次满足时长的间隔须小于一个完整计数周期。
- 程序只依据收到的样本判断，无法观测采样间隔内的变化。实际系统还需要定义采样有效期、通信中断和硬件保护等行为。

## 运行测试

在本目录运行以下命令。需要 CMake 3.20 或更新版本及支持 C11 的编译器。

```text
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

使用 GCC 也可以直接编译，Linux 和 macOS 上运行生成的程序。

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic overcurrent_timer.c test_overcurrent_timer.c -o test_overcurrent_timer
./test_overcurrent_timer
```

测试覆盖时长边界、不等间隔、正常和无效样本清零、回绕与多实例。测试通过仅说明这里的程序符合这些模拟用例。

本示例是 AI 协助编写的参考练习。可以保留测试程序，自己重写 `overcurrent_timer.c`，再用失败用例定位问题并记录修正过程。
