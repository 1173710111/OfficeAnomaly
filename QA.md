# 天美客户端面试 QA（基于当前代码库）

## 真实性核验结论

- 事件消息总线：已发现（`UGameplayMessageSubsystem`）
- 可扩展存档系统：已发现
- 基于 WorldComposition 的关卡加载：当前代码库中未发现该实现（实际为 `LevelStreamingSubsystem`）
- 物品管理系统：已发现
- Jenkins + Unreal 自动打包流水线：当前代码库中未发现该实现

---

### 面试问题
Q1 为什么你没有直接使用UE Delegate，而是设计消息总线？

### 回答
我在这个项目里不是自己写了一套 MessageBus，而是统一用 `UGameplayMessageSubsystem` 做总线层。原因是模块很多（UI、存档、进度、关卡、状态机），如果全靠直接 Delegate 互绑，依赖会变成网状。现在改成“GameplayTag 频道 + 结构体消息”，发布方不关心订阅方是谁，系统间只约定消息类型和频道，耦合度更低，功能扩展时不用改原调用链。

### 代码依据
- `Plugins/GameplayMessageRouter/Source/GameplayMessageRuntime/Public/GameFramework/GameplayMessageSubsystem.h`
- `Source/Gameplay/GameInstances/SaveGame/SaveGameSubsystem.cpp`
- `Source/Gameplay/GameInstances/UI/UIAction/MenuActionSubsystem.cpp`

### 面试官可能追问
你有没有在某些高频路径保留直接 Delegate，而不是全部上总线？

---

### 面试问题
Q2 描述你的消息分发架构。

### 回答
架构是“GameInstanceSubsystem 中央路由 + GameplayTag 分层频道 + 类型校验”。监听时通过 `RegisterListener` 绑定 `Channel + Payload Struct`，广播时走 `BroadcastMessageInternal`。分发支持 Tag 父链回溯，比如子频道消息可以命中父频道的部分匹配监听。内部同时维护全局 `ListenerMap` 和按对象维度的 `ObjectChannelListenerMap`，用于定向广播和生命周期解绑。

### 代码依据
- `Plugins/GameplayMessageRouter/Source/GameplayMessageRuntime/Public/GameFramework/GameplayMessageSubsystem.h`
- `Plugins/GameplayMessageRouter/Source/GameplayMessageRuntime/Private/GameFramework/GameplayMessageSubsystem.cpp`

### 面试官可能追问
频道命名规范怎么定？是否做了冲突治理？

---

### 面试问题
Q3 Actor销毁后如何避免悬空引用？

### 回答
这里做了两层保护。第一层是注册成员函数监听时用 `TWeakObjectPtr` 包裹对象，回调前先判空。第二层是消息子系统实现了 `FUObjectDeleteListener`，对象销毁时走 `NotifyUObjectDeleted` 自动调用 `UnregisterListener(Object)`，把该对象名下的监听全部移除，避免悬空回调。

### 代码依据
- `Plugins/GameplayMessageRouter/Source/GameplayMessageRuntime/Public/GameFramework/GameplayMessageSubsystem.h`
- `Plugins/GameplayMessageRouter/Source/GameplayMessageRuntime/Private/GameFramework/GameplayMessageSubsystem.cpp`

### 面试官可能追问
如果对象复用或 PIE 多世界并存，会不会误解绑？

---

### 面试问题
Q4 消息是同步还是异步？

### 回答
当前实现是同步分发。`BroadcastMessage` 直接进入 `BroadcastMessageInternal`，随后当帧遍历监听列表并调用回调，没有队列和线程切换。也就是说发送方会承担回调执行时间，优点是时序明确，缺点是重回调会拉长调用栈。

### 代码依据
- `Plugins/GameplayMessageRouter/Source/GameplayMessageRuntime/Public/GameFramework/GameplayMessageSubsystem.h`
- `Plugins/GameplayMessageRouter/Source/GameplayMessageRuntime/Private/GameFramework/GameplayMessageSubsystem.cpp`

### 面试官可能追问
你会怎么改造成异步队列，且不破坏现有时序依赖？

---

### 面试问题
Q5 大量消息广播时如何保证性能？

### 回答
当前代码做了三件事：按频道查找避免全表扫描、支持对象级 listener map 做定向广播、开启日志走 CVar 开关避免默认字符串拼装开销。另外分发时会先拷贝监听数组，避免回调中增删监听导致迭代器失效。它是一个偏稳定性的实现，不是极限吞吐版本；真到高频事件我会再做频道分片和异步化。

### 代码依据
- `Plugins/GameplayMessageRouter/Source/GameplayMessageRuntime/Private/GameFramework/GameplayMessageSubsystem.cpp`

### 面试官可能追问
你在项目里有识别出哪些消息属于“高频热点”？

---

### 面试问题
Q6 为什么USaveGame不够用？

### 回答
项目里不是“USaveGame 不够用”，而是 `USaveGame` 只做存储载体，不负责跨系统聚合。我们需要把进度、状态机、关卡信息分模块写入同一存档，所以做了 `USaveGameSubsystem` 统一调度，先广播 `MSG_PreSaveGame` 让各子系统写自己的数据，再落盘；读档后再广播 `MSG_PostLoadGame` 恢复运行态。

### 代码依据
- `Source/Gameplay/GameInstances/SaveGame/SaveGameObject.h`
- `Source/Gameplay/GameInstances/SaveGame/SaveGameSubsystem.cpp`

### 面试官可能追问
为什么不用 `Serialize` 直接扫 UObject 图，而是消息驱动聚合？

---

### 面试问题
Q7 你的存档系统如何支持扩展？

### 回答
扩展点是消息协议，不是硬编码接口。新增系统只要监听 `MSG_PreSaveGame/MSG_PostLoadGame` 并读写 `USaveGameObject` 对应字段即可。现有代码里 `GameplayProgressSubsystem`、`StateMachineSubsystem`、`GlobalStateMachineSubsystem`、`LevelManagerSubsystem` 都是这样接入的，彼此之间没有直接依赖调用。

### 代码依据
- `Source/Gameplay/GameInstances/GameplayProgress/GameplayProgressSubsystem.cpp`
- `Source/Gameplay/GameInstances/StateMachine/StateMachineSubsystem.cpp`
- `Source/Gameplay/GameInstances/StateMachine/GlobalStateMachineSubsystem.cpp`
- `Source/Gameplay/GameInstances/LevelManager/LevelManagerSubsystem.cpp`

### 面试官可能追问
你怎么防止一个新模块写坏存档对象导致全局失败？

---

### 面试问题
Q8 如何处理存档版本兼容？

### 回答
按当前代码看，版本兼容机制没有落地。`USaveGameObject` 里没有版本字段，也没有 `CustomVersion/迁移函数`。现有的防护主要是“按标识查不到就报错并拒绝恢复”，比如关卡 ID 找不到会日志报“deprecated or corrupted”。如果面试官问这点，我会明确说这是当前实现缺口。

### 代码依据
- `Source/Gameplay/GameInstances/SaveGame/SaveGameObject.h`
- `Source/Gameplay/GameInstances/LevelManager/LevelManagerSubsystem.cpp`

### 面试官可能追问
如果让你补版本迁移，你会放在哪一层做？

---

### 面试问题
Q9 为什么选择WorldComposition？

### 回答
基于当前代码我不能这么回答，因为当前代码库中未发现该实现。现在落地的是 `ULevelStreamingSubsystem` 做子关卡状态控制（Loaded/Visible/Unloaded），由区域组件触发请求，不是直接看到 `WorldComposition` API 的调用。

### 代码依据
- `Source/Gameplay/WorldInstances/LevelStreaming/LevelStreamingSubsystem.h`
- `Source/Gameplay/WorldInstances/LevelStreaming/LevelStreamingSubsystem.cpp`

### 面试官可能追问
如果简历写了 WorldComposition，但代码是 LevelStreaming，你怎么解释演进过程？

---

### 面试问题
Q10 关卡管理系统负责哪些事情？

### 回答
这里拆成两块：`ULevelManagerSubsystem` 负责“整关切换和关卡标识管理”（OpenLevel、当前关卡记录、存档关卡恢复）；`ULevelStreamingSubsystem` 负责“子关卡流送状态仲裁”，把多个请求方的需求合并成最终状态并驱动 `FlushLevelStreaming`。区域触发层在 `ULevelStreamingAreaComponent`，按内外圈重叠动态发请求和撤销请求。

### 代码依据
- `Source/Gameplay/GameInstances/LevelManager/LevelManagerSubsystem.cpp`
- `Source/Gameplay/WorldInstances/LevelStreaming/LevelStreamingSubsystem.cpp`
- `Source/Gameplay/Components/Area/LevelStreamingAreaComponent.cpp`

### 面试官可能追问
多请求方冲突（一个要卸载，一个要显示）时你的优先级规则是什么？

---

### 面试问题
Q11 如何减少关卡加载卡顿？

### 回答
现有实现里有两个点：第一，优先走异步流送状态切换，只在需要时 `FlushLevelStreaming`；第二，当请求标记为阻塞且存在异步请求 ID 时，再执行 `BlockTillLevelStreamingCompleted`，避免默认全程阻塞。区域组件还把“内圈重叠”作为 `bShouldBlockStreaming` 条件，近距离再强同步，远处保持异步。

### 代码依据
- `Source/Gameplay/WorldInstances/LevelStreaming/LevelStreamingSubsystem.cpp`
- `Source/Gameplay/Components/Area/LevelStreamingAreaComponent.cpp`

### 面试官可能追问
你有没有监控过 `FlushLevelStreaming` 峰值耗时？

---

### 面试问题
Q12 是否采用数据驱动？

### 回答
如果只看 `ItemSystem`，当前不是 DataTable 驱动，模板是代码里注册的（默认武器/药水 ID 写死）。它是“可扩展注册驱动”，通过 `RegisterWeaponTemplate/RegisterPotionTemplate` 在运行时扩展模板。DataTable 在项目里大量用于其他系统（关卡、进度、事件配置），但物品系统目前还没接上 DataTable。

### 代码依据
- `Source/Gameplay/ItemSystem/ItemSystem.cpp`
- `Source/Gameplay/GameInstances/LevelManager/LevelManagerSubsystem.cpp`

### 面试官可能追问
如果要改成策划可配 DataTable，你会怎么做 ID 去重和热更新？

---

### 面试问题
Q13 如何让策划新增物品而无需改代码？

### 回答
按当前实现，完全“零代码”还没达到。现在能做到的是不改工厂核心逻辑：新增物品类型可通过新派生类 + 注册模板接入，工厂不改。但如果目标是策划直接配置，我会把模板来源从 `RegisterDefaultTemplates` 挪到 DataTable/PrimaryDataAsset，并把效果类型做映射工厂。

### 代码依据
- `Source/Gameplay/ItemSystem/ItemSystem.h`
- `Source/Gameplay/ItemSystem/ItemSystem.cpp`
- `Source/Gameplay/ItemSystem/ItemSystemTests.cpp`

### 面试官可能追问
效果参数（加血、加攻）从配置到运行时对象的转换你会怎么设计？

---

### 面试问题
Q14 Jenkins自动化了哪些步骤？

### 回答
当前代码库中未发现该实现。我没有在仓库里找到 `Jenkinsfile`、`.groovy`、`RunUAT` 打包脚本、CI YAML 或批处理流水线文件，所以无法基于代码证明 Jenkins 具体自动化步骤。

### 代码依据
- 全仓检索未命中：`Jenkinsfile` / `*.groovy` / `RunUAT` / `BuildCookRun` / `*.ps1` / `*.bat`

### 面试官可能追问
如果代码仓没有脚本，你能口述你在公司内网 Jenkins 上怎么配置节点和参数吗？

---

### 面试问题
Q15 UE打包流程内部是怎样的？

### 回答
如果限定“基于这个仓库代码”，当前代码库中未发现该实现。我能确认的是项目侧没有提交自动打包脚本或 UAT 封装入口，所以无法引用你项目里的真实流水线实现。若面试现场被问，我会明确区分“UE 通用流程认知”和“本项目仓可证明实现”。

### 代码依据
- 当前仓库未发现 `RunUAT/BuildCookRun/Packaging pipeline` 脚本文件

### 面试官可能追问
你有没有把 `Cook/Build/Stage/Archive` 参数化到 Jenkins Job 里做多平台矩阵？

