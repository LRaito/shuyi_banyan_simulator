# README

## 计算方法
### Python provider
- 每个数据key绑定一个python表达式
- C++向解释器中添加几个函数：
  - expr.get(key: str) -> str: 查询key返回表达式
  - expr.calc(key: str) -> any: 执行key对应的表达式
    - expr.calc('$second')%45  表示从1-44变换 ，$second预定义变量，表示每秒加一
  - expr.set(value: any): 将值赋给当前key(多行语句时使用)，用\n回车，指定给前面的值
- 当执行数据查询时，在python中执行expr.calc(key)

## 测试方法
- 执行配置文件
  - 在工程下构建
  - 执行：./build/src/banyan_simulator ./conf/配置文件
  - exp:./build/src/banyan_simulator ./conf/simulator.json 

- 利用CLI进行调试
  - 进入cli文件夹下: cd cli
  - 1：查询提供者的数据
  - 执行：./simulator_cli.py IP+port 函数名get_providers + 提供者
  - exp: ./simulator_cli.py http://localhost:6340  get_providers p1
  - 2：查询提供者的数据的变量为多少
  - 执行：./simulator_cli.py IP+port 函数名get_providers_key + 提供者 + “变量名”
  - exp: ./simulator_cli.py http://localhost:6340  get_providers_key cnc "程序编号"



## 使用方法
- 启动方法
  - 在banyan工程启动模拟器
  - 树莓派下打开/usr/local/banyan/simulator/conf 
  - 启动模拟器服务 systemctl start banyan_simulator.service
  - 如果新增一个模拟器文件，可指定配置文件下的启动 ./banyan_simulator conf/simulator_.json
  - 直接启动 ./banyan_simulator 配置文件路径
  - 安装后启动 systemctl start banyan_simulator，安装后默认配置文件 /usr/local/banyan/simulator/conf/simulator.json
