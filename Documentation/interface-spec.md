# VIRTUAL SENSOR INTERFACE SPECIFICATION

## 1. Project Title
Simulated Sensor Monitor – Embedded Systems Internship Task 01.

## 2. Introduction
This project defines a virtual sensor interface for a simulated sensor monitoring system. It uses synthetic practice data to represent voltage, current and temperature sensor readings.

## 3. Objective
The main objective is to define sensor input fields, data types, measurement units and validation rules.

## 4. Sensor Types and Units

| Sensor | Unit | Symbol |
|---|---|---|
| Voltage | Volt | V |
| Current | Ampere | A |
| Temperature | Degree Celsius | °C |

Note: These units are assumed for this fictional practice project because the original dataset does not specify units.

## 5. Interface Field Specification

| Field | Data Type | Description |
|---|---|---|
| sample_id | String | Unique sample identifier |
| timestamp | DateTime | ISO 8601 UTC timestamp |
| sensor | String | Sensor type |
| value | Numeric | Sensor measurement |
| threshold | Numeric | Sensor threshold |
| status | String | Current status |

## 6. Input Format
The input data is provided in CSV format with 24 synthetic records and 6 fields.

## 7. Validation Rules

1. Sample ID must not be empty.
2. Timestamp must follow ISO 8601 format.
3. Sensor must be voltage, current or temperature.
4. Value must be numeric and non-negative.
5. Threshold must be numeric and positive.
6. Status must be open, pending or closed.
7. Missing values must be reported and not silently replaced.
8. Value and threshold must use the same unit for a given sensor.

## 8. Error Handling

Invalid records must be identified and reported.

Empty input files must produce a clear error message.

The original input file must remain unchanged.

## 9. Assumptions

- All input records are synthetic.
- Voltage is measured in Volts.
- Current is measured in Amperes.
- Temperature is measured in Degrees Celsius.
- Timestamps use UTC.
- Sensor readings must be non-negative.

## 10. Limitations

- No physical sensors are connected.
- All sensor readings are fictional.
- No real-time hardware monitoring is performed.
- Sensor units are assumed for practice purposes.

## 11. Conclusion

The virtual sensor interface defines the required fields, data types, units and validation rules. It provides a standard structure for processing and validating simulated sensor data.