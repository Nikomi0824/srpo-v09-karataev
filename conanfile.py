from conan import ConanFile
from conan.tools.cmake import CMake, cmake_layout

class SrpoV09(ConanFile):
    name = "srpo-v09-logger"
    version = "0.1.0"
    settings = "os", "compiler", "build_type", "arch"
    generators = "CMakeDeps", "CMakeToolchain"
    exports_sources = "CMakeLists.txt", "include/*", "src/*"

    def layout(self):
        cmake_layout(self)

    def requirements(self):
        # self.test_requires("gtest/1.15.0")
        pass

    def build(self):
        cmake = CMake(self)
        cmake.configure(variables={"SRPO_APPS": "OFF", "SRPO_TESTS": "OFF"})
        cmake.build()

    def package(self):
        cmake = CMake(self)
        cmake.install()

    def package_info(self):
        self.cpp_info.libs = ["logger"]