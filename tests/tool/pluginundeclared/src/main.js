// A fixture of tests/run-tests.sh: its build must fail on the plugin it
// imports without declaring it.
import { add } from "plugin/test-hello";

export function load() {
    console.log(add(1, 2));
}
