// Declarative pipeline for the bubble sort demo.
// Agent needs: gcc, g++, make, libgtest-dev, cppcheck, gcovr (see README).
pipeline {
    agent any

    options {
        timestamps()
        timeout(time: 15, unit: 'MINUTES')
    }

    stages {
        stage('Quality gate') {
            steps {
                // Builds with -Werror, runs gtest, cppcheck, MISRA subset, coverage.
                // Fails the build when a mandatory gate fails.
                sh 'make clean && scripts/run_checks.sh'
            }
        }
    }

    post {
        always {
            junit allowEmptyResults: true, testResults: 'build/reports/gtest.xml'
            archiveArtifacts artifacts: 'build/reports/**', allowEmptyArchive: true
        }
    }
}
