# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

This is a C++ Gas Analyzer application built with Visual Studio 2015 (v140 toolset) that performs gas concentration analysis using spectral data processing and mathematical modeling. The system supports two types of gas measurement models: concentration-based and partial pressure-based calculations.

## Build Commands

- **Build Solution**: Open `GasAnalyzer.sln` in Visual Studio and build, or use MSBuild:
  ```
  msbuild GasAnalyzer.sln /p:Configuration=Release /p:Platform=x64
  ```
- **Debug Build**: Use Configuration=Debug instead of Release
- **Platforms**: Supports both Win32 and x64 architectures
- **Dependencies**: 
  - OpenCV 4.9.0 is required and configured for x64 Release builds (in `Include-opencv/`)
  - MATLAB Coder generated libraries for baseline correction and peak fitting (in `Include-MatLab/`)
  - Custom calibration fitting library (in `Include-cal-fit/`)
- **Executable Location**: Built executables are in `Debug/`, `Release/`, or `x64/Release/` directories

## Architecture Overview

The codebase follows an object-oriented design with clear separation of concerns:

### Core Classes and Components

#### 1. Gas Model Interface (`IGasModel.h`)
**Abstract Base Class** defining the contract for all gas models.

**Key Structures:**
- `CalculationContext`: Contains contextual information for calculations
  - `double totalPressure_Pa = 101325.0` (default: 1 standard atmosphere)

**Pure Virtual Methods:**
- `calculateConcentration(double rawSignal, const CalculationContext& context)`: Converts raw signal to concentration
- `getModelName()`: Returns model identifier
- `getGasName()`: Returns target gas type  
- `getModelType()`: Returns model type string

#### 2. Concentration Model (`ConcentrationModel.h`)
**Concrete Implementation** for direct concentration measurement using linear model `Y = a*X + b`.

**Constructor:**
- `ConcentrationModel(modelName, gasName, slope, intercept)`

**Public Methods:**
- All `IGasModel` interface methods (overridden)
- `getSlope()`: Returns coefficient 'a'
- `getIntercept()`: Returns coefficient 'b'
- `getCreationTimestamp()`: Returns creation time

**Private Members:**
- `m_modelName`, `m_gasName`: String identifiers
- `m_slope`, `m_intercept`: Model coefficients
- `m_creationTimestamp`: Creation timestamp

#### 3. Partial Pressure Model (`PartialPressureModel.h`) 
**Concrete Implementation** for partial pressure calculation using linear model `Y = k*X` (no intercept).

**Constructor:**
- `PartialPressureModel(modelName, gasName, slope)`

**Public Methods:**
- All `IGasModel` interface methods (overridden)
- Converts partial pressure to ppm using: `ppm = (partialPressure / totalPressure) * 10^6`
- `getSlope()`: Returns coefficient 'k'
- `getCreationTimestamp()`: Returns creation time

**Private Members:**
- `m_modelName`, `m_gasName`: String identifiers
- `m_slope`: Model coefficient (no intercept)
- `m_creationTimestamp`: Creation timestamp

#### 4. Model Manager (`ModelManager.h`)
**Central Registry** for gas model lifecycle management.

**Key Types:**
- `ModelType` enum: `Concentration`, `PartialPressure`

**Public Methods:**
- `createNewModel(modelType, modelName, gasName, calibrationPoints)`: Creates and stores new model
- `renameModel(oldName, newName)`: Renames existing model
- `deleteModel(modelName)`: Removes model from registry
- `getModel(modelName)`: Returns const pointer to model
- `getAllModelNames()`: Returns list of all model names
- `loadModelsFromFile(filePath)`: Loads models from file
- `saveModelsToFile(filePath)`: Saves current models to file

**Private Members:**
- `m_modelRegistry`: `std::map<string, unique_ptr<IGasModel>>` storage

#### 5. Data Processor (`SpectrumProcessor.h`) 
**Static Utility Class** for spectral data processing pipeline. 

**Key Data Structures:**
- `SpectrumData`: Type alias for `std::vector<double>` (Y-axis data)
- `Spectrum`: Contains `DataX` and `DataY` vectors
- `PeakInfo`: Contains peak metadata (position, height, width, area)
- `FwhmAreaResult`: Contains FWHM and area calculations

**Static Methods:**
- `correctBaselineAndFindPeak()`: BEADS baseline correction with peak detection
- `correctBaselineGlobal()`: Global baseline correction using external library
- `findPeaksAuto()`: Automatic peak detection with thresholds
- `findPeakManual()`: Manual peak detection at target position
- `smoothSpectrum()`: Spectral smoothing (moving average)
- `calculateFwhmAndArea()`: FWHM and area calculations for known peaks

#### 6. Model Fitter (`ModelFitter.h`)
**Static Utility Class** for creating models from calibration data.

**Key Data Structures:**
- `DataPoint`: X-Y coordinate pairs for calibration data
  - `double x_value`: Independent variable (concentration/pressure)
  - `double y_value`: Dependent variable (signal)

**Static Methods:**
- `fitConcentrationModel(modelName, gasName, calibrationPoints)`: Creates ConcentrationModel using least squares regression
- `fitPartialPressureModel(modelName, gasName, calibrationPoints)`: Creates PartialPressureModel using forced-through-origin regression

#### 7. File Manager (`FileManager.h`)
**Static Utility Class** for spectral data I/O operations.

**Key Data Structures:**
- `Spectrum`: Contains `DataX` and `DataY` vectors for spectral data

**Static Methods:**
- `loadSpectrum(filePath, outSpectrum)`: Loads spectrum from file with automatic format detection
- `saveSpectrum(filePath, spectrum)`: Saves spectrum to file with format-based delimiter selection

### Data Flow Architecture

```
Raw Spectrum Data → DataProcessor → ProcessedPeak → ModelManager → IGasModel → Concentration
                                                      ↑
                              Calibration Data → ModelFitter → Fitted Models
```

### Key Data Structures Summary

**Calibration and Calculation:**
- `DataPoint`: X-Y coordinate pairs for model calibration
- `CalculationContext`: Contains total pressure for gas concentration calculations

**Spectral Processing:**
- `Spectrum`: X-Y data vectors for spectral information  
- `SpectrumData`: Type alias for Y-axis intensity data
- `PeakInfo`: Complete peak metadata (position, height, width, area, number)
- `FwhmAreaResult`: FWHM and area calculation results

**Model Management:**
- `ModelType`: Enum for model type selection (Concentration/PartialPressure)

## Development Notes

- Multiple main files exist for different testing scenarios:
  - `Main02_ByOpencv.cpp`: OpenCV integration tests
  - `Main03_TestManager.cpp`, `Main04_TestManager_new.cpp`: Model management testing
  - `Main05_FileManager.cpp`: File I/O functionality testing  
  - `Main06-CorrectLine.cpp`: Baseline correction testing
  - `Main07-DataProcess.cpp`: Data processing pipeline testing
  - `Main08-Opencv.cpp`: OpenCV-specific operations
- OpenCV integration is configured only for x64 Release builds
- MATLAB Coder integration for advanced signal processing algorithms
- Chinese comments throughout the codebase indicate original development language
- Uses modern C++ features like smart pointers and enum classes
- Static utility classes prevent instantiation and emphasize stateless design

## File Structure

- Core model classes: `*Model.h/cpp` files
- Utility classes: `DataProcessor`, `ModelFitter`, `ModelManager`
- Test/example programs: `Main*.cpp` files
- Build artifacts organized in platform-specific subdirectories