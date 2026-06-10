# ⚡ **Chopper Controller — STM32F334R8 (2 Half‑Bridges, HRTIM, PID, Modbus RTU)**

## 📘 **Описание проекта**
Контроллер на **STM32F334R8** управляет двумя силовыми полумостами.  
Используется **таймер высокого разрешения HRTIM**, что позволяет формировать точный ШИМ для силовой электроники.

Контроллер работает в двух режимах:

- **PWM‑режим** — управление по заданной скважности  
- **Токовый режим (PID)** — управление по обратной связи с ПИД‑регулятором для каждого канала  

Связь с главным контроллером осуществляется по **RS‑485 (Modbus RTU)**.

---

# 🧩 **Основные возможности**

- Управление **двумя полумостами**  
- Использование **HRTIM** для высокоточного ШИМ  
- Два режима работы:
  - **PWM‑управление**
  - **Токовый режим с PID**  
- Обработка ошибок и аварий  
- Modbus RTU (slave)  
- EEPROM‑сохранение PID‑коэффициентов  
- Машина состояний с обработкой:
  - входных команд  
  - регулятора  
  - фазового управления  
  - ошибок  
  - медленных/средних/быстрых процессов  

---

# 📡 **Связь**

### **Интерфейс**
- RS‑485  
- UART (Modbus RTU slave)

### **Поддерживаемые функции**
- `0x03` — Read Holding Registers  
- `0x06` — Write Single Register  
- `0x10` — Write Multiple Registers  

---

# 🔧 **Аппаратная часть**

- **MCU:** STM32F334R8  
- **Таймер:** HRTIM (High Resolution Timer)  
- **ADC:** многоканальный, используется для измерения тока  
- **Два силовых полумоста**  
- **RS‑485 трансивер**  
- **EEPROM (внутренняя/внешняя)** для хранения PID  

---

# 🧠 **Машина состояний**


````markdown
```mermaid
stateDiagram-v2
    [*] --> IDLE

    IDLE --> INPUT        : Init: Reg,Phase,Modbus
    INPUT --> MODBUS      : eMBPoll()
    INPUT --> OUTPUT
    MODBUS --> INPUT

    OUTPUT --> ADC
    ADC --> SET_PHASE     : manual / auto logic
    ADC --> REGULATOR     : auto mode + current monitor

    REGULATOR --> INPUT   : normal cycle
    REGULATOR --> SET_PHASE : fire start / wait current
    REGULATOR --> REGULATOR_ERROR : error

    SET_PHASE --> INPUT

    ON --> INPUT
    OFF --> INPUT

    PID_WRITE --> INPUT

    HIGHT_PROCESS --> INPUT
    MEDIUM_PROCESS --> INPUT
    SLOW_PROCESS --> INPUT

    ERROR --> INPUT

    CALC_SLOPE --> INPUT
```
````

---

# 🧩 **Описание состояний**

## **ST_IDLE**
- Чтение адреса устройства  
- Инициализация Modbus  
- Инициализация регистров и фаз  
- Переход в `ST_INPUT`

## **ST_INPUT**
- Чтение адреса  
- Подготовка данных  
- Переход в `ST_OUTPUT`

## **ST_MOD_BUS**
- Обработка Modbus  
- При ошибке — повторное включение стека  

## **ST_OUTPUT**
- Переход в `ST_ADC`

## **ST_ADC**
Логика:

### Manual mode
- PWM задаётся напрямую  
- Регуляторы выключены  

### Auto mode
- Если процесс = `P_CURR_MONITOR` → переход в `ST_REGULATOR`  
- Если процесс < `P_CURR_MONITOR` → переход в `ST_SET_PHASE`

## **ST_REGULATOR**
- Включение/выключение регуляторов  
- PID‑управление двумя каналами  
- Переходы:
  - в `ST_INPUT` — нормальный цикл  
  - в `ST_SET_PHASE` — fire start / wait current  
  - в `ST_REGULATOR_ERROR` — ошибка  

## **ST_SET_PHASE**
- Установка фазы ШИМ  
- Проверка компараторов  
- Переход в `ST_INPUT`

## **ST_PID_WRITE**
- Запись PID в EEPROM  
- Переход в `ST_INPUT`

## **ST_HIGHT_PROCESS / ST_MEDIUM_PROCESS / ST_SLOW_PROCESS**
- Обработка ошибок, термоконтроль, фазовые ошибки  
- Переход в `ST_INPUT`

## **ST_ERROR**
- Сброс флага ошибки  
- Переход в `ST_INPUT`

## **ST_CALC_SLOPE**
- Расчёт DAC‑буфера  
- Сброс флагов  
- Переход в `ST_INPUT`

---

# 🧪 **Тестирование**

- Проверка Modbus через Modbus Poll  
- Осциллографирование HRTIM сигналов  
- Проверка PID на нагрузке  
- Тестирование фазовых переходов  

---
