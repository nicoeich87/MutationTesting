# Mutation Testing Example

This is an example repository for the purpose of demonstrating mutation testing with IEEE 754 floating-point addition.

## About

This repository was created for a C++ conference presentation on mutation testing. It demonstrates:

- **IEEE 754 single-precision floating-point addition emulation**
- **Comprehensive test suite** using Google Test
- **Mutation testing** with Mull to improve test quality
- **DevContainer setup** for easy reproducibility

## Getting Started

A devcontainer is provided to facilitate easy setup of the development environment with all necessary dependencies pre-installed.

Build and run:
```bash
# Build the project
cd build && make

# Run tests
./test/mainTest

# Run mutation testing
mull-runner-18 test/mainTest
```
## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## Resources

For more information on mutation testing and Mull, please refer to the [Mull documentation](https://mull.readthedocs.io/en/latest/).