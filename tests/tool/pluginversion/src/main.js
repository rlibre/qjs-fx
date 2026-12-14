// A fixture of tests/run-tests.sh: its build must fail on the version of the
// plugin it declares, not "major.minor".
import { add } from "plugin/test-hello";

export function load() {
    console.log(add(1, 2));
}
