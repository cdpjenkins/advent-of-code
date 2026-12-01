plugins {
    kotlin("jvm") version "2.4.21"
}

group = "com.cdpjenkins"
version = "1.0-SNAPSHOT"

repositories {
    mavenCentral()
}

dependencies {
    testImplementation(kotlin("test"))
    testImplementation("io.kotest:kotest-assertions-core:5.5.4")
    testImplementation("org.junit.jupiter:junit-jupiter-params")
}

kotlin {
    jvmToolchain(25)
}

tasks.test {
    useJUnitPlatform()
}