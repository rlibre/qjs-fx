// A fixture of tests/run-tests.sh: its build must fail on the model it imports.
import model from "./model.gltf" with { type: "model" };

export function load() {
    console.log(model.byteLength);
}
