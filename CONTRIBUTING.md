# Contributing to CubeSat Mission Control Dashboard

First off, thank you for considering contributing to the CubeSat Mission Control Dashboard! 🎉

## 🌟 How Can I Contribute?

### Reporting Bugs

If you find a bug, please create an issue with:
- **Clear title** describing the problem
- **Steps to reproduce** the issue
- **Expected behavior** vs actual behavior
- **Hardware used** (ESP32 model, sensors, etc.)
- **Screenshots** (if applicable)
- **Firmware version** or commit hash

### Suggesting Enhancements

Enhancement suggestions are welcome! Please:
- Explain the feature clearly
- Describe the use case
- Note if it requires new hardware
- Check if it's already been requested

### Pull Requests

1. Fork the repo
2. Create a feature branch (`git checkout -b feature/AmazingFeature`)
3. Make your changes
4. Test thoroughly (hardware + dashboard)
5. Commit with clear messages
6. Push to your fork
7. Open a Pull Request

## 📝 Code Style

### Arduino/C++
```cpp
// Use descriptive variable names
int sensorValue = 0;  // Good
int sv = 0;           // Avoid

// Comment complex logic
// Calculate altitude from pressure using barometric formula
altitude = 44330 * (1 - pow(pressure/1013.25, 0.1903));

// Consistent spacing
if (condition) {
    doSomething();
}
```

### JavaScript
```javascript
// Use camelCase
const sensorData = {};

// Arrow functions for callbacks
fetch(url).then(response => response.json());

// Clear comments
// Update chart every 200ms
setInterval(updateChart, 200);
```

### Documentation
- Use clear, concise language
- Include code examples where relevant
- Add screenshots for UI changes
- Update README.md if adding features

## 🧪 Testing

Before submitting:
- [ ] Firmware compiles without errors
- [ ] Tested on actual hardware (if applicable)
- [ ] Dashboard loads and updates correctly
- [ ] No console errors (F12)
- [ ] Documentation updated

## 📜 License

By contributing, you agree that your contributions will be licensed under the MIT License.

## 💬 Questions?

Open a Discussion or contact via Issues. We're here to help!

Thank you for making this project better! 🚀
